#include "platform.h"
#include "copydesk.h"
#include "window.h"
#include "acme_windowing_jammy_wayland/runtime.h"
#include "acme/platform/system.h"
#include "acme/prototype/prototype/memory.h"
#include "acme/prototype/prototype/url.h"
#include "acme/prototype/string/base64.h"
#include "aura/graphics/image/context.h"
#include "aura/graphics/image/image.h"

#include <cstring>
#include <cctype>

namespace windowing_jammy_wayland
{
   namespace
   {
      bool is_drive_file(const ::scoped_string & uri)
      {
         return uri.case_insensitive_begins("google-drive://")
            && uri.size() > ansi_length("google-drive://");
      }

      bool is_clipboard_line(const ::scoped_string & line)
      {
         for (auto ch : line)
            if (ch == '\0' || ch == '\r' || ch == '\n') return false;
         return true;
      }

      ::string local_path_from_uri(::string uri)
      {
         if (!uri.case_insensitive_begins_eat("file:")) return {};
         if (uri.begins_eat("//"))
            uri.case_insensitive_begins_eat("localhost");
         if (!uri.begins("/") || uri.contains("?") || uri.contains("#")) return {};

         // The shared decoder treats '+' as a space for query strings.
         uri.find_replace("+", "%2B");
         for (character_count i = 0; i < uri.size(); ++i)
         {
            if (uri[i] == '\0') return {};
            if (uri[i] != '%') continue;
            if (i + 2 >= uri.size()
               || !std::isxdigit(static_cast<unsigned char>(uri[i + 1]))
               || !std::isxdigit(static_cast<unsigned char>(uri[i + 2]))) return {};
            i += 2;
         }
         auto path = ::url::decode(uri);
         return is_clipboard_line(path) ? path : ::string{};
      }

      bool parse_file_list(const ::string & offer, bool gnome, ::file::path_array_base & paths,
         ::user::copydesk::enum_op & operation)
      {
         ::string_array_base lines;
         lines.add_lines(offer);
         ::collection::index first = 0;
         auto mode = ::user::copydesk::e_op_copy;
         if (gnome)
         {
            if (lines.is_empty()) return false;
            const auto header = lines.first().trimmed();
            if (header == "cut") mode = ::user::copydesk::e_op_cut;
            else if (header != "copy") return false;
            first = 1;
         }
         ::file::path_array_base localPaths;
         for (; first < lines.size(); ++first)
         {
            auto line = lines[first].trimmed();
            if (line.is_empty() || line.begins("#")) continue;
            auto path = is_drive_file(line) && is_clipboard_line(line) ? line : local_path_from_uri(line);
            if (path.has_character()) localPaths.add(::file::path(path));
         }
         if (localPaths.is_empty()) return false;
         paths = ::transfer(localPaths);
         operation = mode;
         return true;
      }
   }

   ::acme_windowing_jammy_wayland::runtime * copydesk::clipboard_runtime() const
   {
      auto window = dynamic_cast<::acme_windowing_jammy_wayland::window *>(m_pwindow);
      return window ? window->m_pacmewindowingjammywaylandruntime.get() : nullptr;
   }

   bool copydesk::_set_plain_text(const ::scoped_string & text)
   {
      auto runtime = clipboard_runtime();
      return runtime && runtime->set_clipboard_text(text);
   }

   bool copydesk::_get_plain_text(::string & text)
   {
      auto runtime = clipboard_runtime();
      return runtime && runtime->get_clipboard_text(text);
   }

   bool copydesk::_has_plain_text()
   {
      auto runtime = clipboard_runtime();
      return runtime && runtime->has_clipboard_text();
   }

   bool copydesk::_has_filea()
   {
      auto runtime = clipboard_runtime();
      return runtime && runtime->has_clipboard_file_list();
   }

   bool copydesk::_get_filea(::file::path_array_base & paths, enum_op & operation)
   {
      auto runtime = clipboard_runtime();
      if (!runtime) return false;
      ::string offer;
      for (bool gnome : {true, false})
         if (runtime->get_clipboard_file_list(offer, gnome) && parse_file_list(offer, gnome, paths, operation))
            return true;
      return false;
   }

   bool copydesk::_set_filea(const ::file::path_array_base & paths, enum_op operation)
   {
      auto runtime = clipboard_runtime();
      if (!runtime || paths.is_empty() || (operation != e_op_copy && operation != e_op_cut))
         return false;
      ::string uris;
      ::string gnome = operation == e_op_cut ? "cut" : "copy";
      for (const auto & path : paths)
      {
         ::string uri = path;
         if (!is_clipboard_line(uri)) return false;
         if (uri.begins("/"))
            uri = "file://" + ::url::encode_path(uri);
         else if (!is_drive_file(uri))
            return false;
         uris += uri + "\r\n";
         gnome += "\n" + uri;
      }
      return runtime->set_clipboard_file_list(uris, gnome);
   }

   bool copydesk::has_plain_text()
   {
      return ::user::copydesk::has_plain_text() || _has_image();
   }

   bool copydesk::get_plain_text(::string & text, enum_flag flags)
   {
      if (!(flags & e_flag_prevent_data_blob) && get_png_data_uri(text))
         return true;
      return ::user::copydesk::get_plain_text(text, e_flag_prevent_data_blob);
   }

   bool copydesk::_has_image()
   {
      auto runtime = clipboard_runtime();
      return runtime && runtime->has_clipboard_png();
   }

   bool copydesk::get_png_data_uri(::string & uri)
   {
      auto runtime = clipboard_runtime();
      ::memory png;
      constexpr unsigned char signature[] = {0x89, 'P', 'N', 'G', 0x0d, 0x0a, 0x1a, 0x0a};
      if (!runtime || !runtime->get_clipboard_png(png) || png.size() < static_cast<memsize>(sizeof(signature))
         || std::memcmp(png.data(), signature, sizeof(signature)) != 0)
         return false;
      uri = "data:image/png;base64," + system()->base64()->encode(png);
      return true;
   }

   bool copydesk::_desk_to_image(::image::image * destination)
   {
      ::string uri;
      if (!destination || !get_png_data_uri(uri)) return false;
      image()->_get_image(destination, uri);
      return destination->is_ok();
   }
}
