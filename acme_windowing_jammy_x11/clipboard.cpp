#include "platform.h"
#include "clipboard.h"
#include "acme/prototype/prototype/memory.h"

#include <X11/Xlib.h>
#include <X11/Xatom.h>
#include <poll.h>
#include <algorithm>
#include <chrono>
#include <cstring>


namespace acme_windowing_jammy_x11
{

   void x11_clipboard::initialize(_XDisplay * dpy, x11_window_handle root)
   {
      display = dpy;
      if (!display || !root) return;

      atom_clipboard = XInternAtom(display, "CLIPBOARD", False);
      atom_targets = XInternAtom(display, "TARGETS", False);
      atom_utf8_string = XInternAtom(display, "UTF8_STRING", False);
      atom_string = XA_STRING;
      atom_text = XInternAtom(display, "TEXT", False);
      atom_text_plain_utf8 = XInternAtom(display, "text/plain;charset=utf-8", False);
      atom_text_uri_list = XInternAtom(display, "text/uri-list", False);
      atom_gnome_copied_files = XInternAtom(display, "x-special/gnome-copied-files", False);
      atom_image_png = XInternAtom(display, "image/png", False);
      atom_incr = XInternAtom(display, "INCR", False);
      atom_selection_prop = XInternAtom(display, "JAMMY_X11_CLIPBOARD_PROP", False);

      window = XCreateSimpleWindow(display, root, -10, -10, 1, 1, 0, 0, 0);
      XSelectInput(display, window, PropertyChangeMask);
   }

   void x11_clipboard::clear()
   {
      if (display && window)
      {
         XDestroyWindow(display, window);
      }
      window = 0;
      display = nullptr;
      owns_selection = false;
      has_owned_text = false;
      has_owned_files = false;
      owned_text.empty();
      owned_uris.empty();
      owned_gnome_files.empty();
   }

   void x11_clipboard::handle_selection_clear()
   {
      owns_selection = false;
      has_owned_text = false;
      has_owned_files = false;
      owned_text.empty();
      owned_uris.empty();
      owned_gnome_files.empty();
   }

   void x11_clipboard::handle_selection_request(void * xevent)
   {
      if (!display || !xevent) return;
      auto & req = static_cast<XEvent *>(xevent)->xselectionrequest;

      XEvent reply = {};
      reply.xselection.type = SelectionNotify;
      reply.xselection.display = req.display;
      reply.xselection.requestor = req.requestor;
      reply.xselection.selection = req.selection;
      reply.xselection.target = req.target;
      reply.xselection.property = None;
      reply.xselection.time = req.time;

      Atom prop = req.property != None ? req.property : req.target;

      if (owns_selection && req.selection == atom_clipboard)
      {
         if (req.target == atom_targets)
         {
            Atom targets[8];
            int count = 0;
            targets[count++] = atom_targets;
            if (has_owned_text)
            {
               targets[count++] = atom_utf8_string;
               targets[count++] = atom_text_plain_utf8;
               targets[count++] = atom_text;
               targets[count++] = atom_string;
            }
            if (has_owned_files)
            {
               targets[count++] = atom_text_uri_list;
               targets[count++] = atom_gnome_copied_files;
            }
            XChangeProperty(display, req.requestor, prop, XA_ATOM, 32, PropModeReplace,
               reinterpret_cast<const unsigned char *>(targets), count);
            reply.xselection.property = prop;
         }
         else if (has_owned_text && (req.target == atom_utf8_string || req.target == atom_text_plain_utf8
            || req.target == atom_text || req.target == atom_string))
         {
            XChangeProperty(display, req.requestor, prop, req.target, 8, PropModeReplace,
               reinterpret_cast<const unsigned char *>(owned_text.c_str()),
               static_cast<int>(owned_text.size()));
            reply.xselection.property = prop;
         }
         else if (has_owned_files && req.target == atom_text_uri_list)
         {
            XChangeProperty(display, req.requestor, prop, req.target, 8, PropModeReplace,
               reinterpret_cast<const unsigned char *>(owned_uris.c_str()),
               static_cast<int>(owned_uris.size()));
            reply.xselection.property = prop;
         }
         else if (has_owned_files && req.target == atom_gnome_copied_files)
         {
            XChangeProperty(display, req.requestor, prop, req.target, 8, PropModeReplace,
               reinterpret_cast<const unsigned char *>(owned_gnome_files.c_str()),
               static_cast<int>(owned_gnome_files.size()));
            reply.xselection.property = prop;
         }
      }

      XSendEvent(display, req.requestor, False, 0, &reply);
      XFlush(display);
   }

   bool x11_clipboard::set_text(const ::scoped_string & text)
   {
      if (!display || !window) return false;
      owned_text = text;
      owned_uris.empty();
      owned_gnome_files.empty();
      has_owned_text = true;
      has_owned_files = false;
      XSetSelectionOwner(display, atom_clipboard, window, CurrentTime);
      XFlush(display);
      owns_selection = (XGetSelectionOwner(display, atom_clipboard) == window);
      return owns_selection;
   }

   bool x11_clipboard::set_file_list(const ::scoped_string & uris, const ::scoped_string & gnome)
   {
      if (!display || !window) return false;
      owned_text.empty();
      owned_uris = uris;
      owned_gnome_files = gnome;
      has_owned_text = false;
      has_owned_files = true;
      XSetSelectionOwner(display, atom_clipboard, window, CurrentTime);
      XFlush(display);
      owns_selection = (XGetSelectionOwner(display, atom_clipboard) == window);
      return owns_selection;
   }

   bool x11_clipboard::read_selection(unsigned long target_atom, ::memory & data, unsigned long & actual_type)
   {
      data.clear();
      actual_type = None;
      if (!display || !window || !target_atom) return false;
      if (XGetSelectionOwner(display, atom_clipboard) == None) return false;

      XDeleteProperty(display, window, atom_selection_prop);
      XConvertSelection(display, atom_clipboard, target_atom, atom_selection_prop, window, CurrentTime);
      XFlush(display);

      const auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(500);
      bool notified = false;
      bool succeeded = false;

      while (!notified && std::chrono::steady_clock::now() < deadline)
      {
         XEvent ev;
         if (XCheckTypedWindowEvent(display, window, SelectionNotify, &ev))
         {
            if (ev.xselection.selection == atom_clipboard && ev.xselection.target == target_atom)
            {
               notified = true;
               succeeded = (ev.xselection.property != None);
               break;
            }
            continue;
         }
         // Answer any incoming selection request while waiting so we never self-deadlock.
         if (XCheckTypedEvent(display, SelectionRequest, &ev))
         {
            handle_selection_request(&ev);
            continue;
         }
         pollfd pfd = {ConnectionNumber(display), POLLIN, 0};
         auto remaining = std::chrono::duration_cast<std::chrono::milliseconds>(
            deadline - std::chrono::steady_clock::now()).count();
         if (remaining <= 0) break;
         poll(&pfd, 1, static_cast<int>(std::min<long long>(remaining, 25)));
         XEventsQueued(display, QueuedAfterReading);
      }

      if (!succeeded) return false;

      Atom type = None;
      int format = 0;
      unsigned long nitems = 0;
      unsigned long bytes_after = 0;
      unsigned char * prop_data = nullptr;

      if (XGetWindowProperty(display, window, atom_selection_prop, 0, 1024 * 1024 * 4, True,
         AnyPropertyType, &type, &format, &nitems, &bytes_after, &prop_data) != Success)
      {
         return false;
      }

      if (type == atom_incr)
      {
         if (prop_data) XFree(prop_data);
         const auto incr_deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(1500);
         while (std::chrono::steady_clock::now() < incr_deadline)
         {
            XEvent ev;
            if (XCheckTypedWindowEvent(display, window, PropertyNotify, &ev))
            {
               if (ev.xproperty.atom != atom_selection_prop || ev.xproperty.state != PropertyNewValue)
                  continue;
               Atom chunk_type = None;
               int chunk_format = 0;
               unsigned long chunk_items = 0;
               unsigned long chunk_after = 0;
               unsigned char * chunk_data = nullptr;
               if (XGetWindowProperty(display, window, atom_selection_prop, 0, 1024 * 1024 * 4, True,
                  AnyPropertyType, &chunk_type, &chunk_format, &chunk_items, &chunk_after, &chunk_data) == Success)
               {
                  if (chunk_items == 0)
                  {
                     if (chunk_data) XFree(chunk_data);
                     return data.size() > 0;
                  }
                  actual_type = chunk_type;
                  const size_t unit = chunk_format == 32 ? sizeof(long) : (chunk_format == 16 ? 2 : 1);
                  if (chunk_data)
                  {
                     data.append(chunk_data, chunk_items * unit);
                     XFree(chunk_data);
                  }
               }
               continue;
            }
            pollfd pfd = {ConnectionNumber(display), POLLIN, 0};
            auto remaining = std::chrono::duration_cast<std::chrono::milliseconds>(
               incr_deadline - std::chrono::steady_clock::now()).count();
            if (remaining <= 0) break;
            poll(&pfd, 1, static_cast<int>(std::min<long long>(remaining, 25)));
            XEventsQueued(display, QueuedAfterReading);
         }
         return data.size() > 0;
      }

      actual_type = type;
      if (prop_data && nitems > 0)
      {
         const size_t unit = format == 32 ? sizeof(long) : (format == 16 ? 2 : 1);
         data.assign(prop_data, nitems * unit);
      }
      if (prop_data) XFree(prop_data);
      return type != None;
   }

   bool x11_clipboard::query_targets(::array<unsigned long> & targets)
   {
      targets.erase_all();
      ::memory raw;
      unsigned long actual_type = None;
      if (!read_selection(atom_targets, raw, actual_type) || raw.size() < static_cast<memsize>(sizeof(Atom)))
         return false;
      const auto count = static_cast<size_t>(raw.size()) / sizeof(Atom);
      const auto * atoms = reinterpret_cast<const Atom *>(raw.data());
      for (size_t i = 0; i < count; ++i)
         targets.add(static_cast<unsigned long>(atoms[i]));
      return !targets.is_empty();
   }

   bool x11_clipboard::has_target(unsigned long target_atom)
   {
      ::array<unsigned long> targets;
      if (!query_targets(targets)) return false;
      for (const auto a : targets)
         if (a == target_atom) return true;
      return false;
   }

   bool x11_clipboard::has_text()
   {
      if (owns_selection) return has_owned_text;
      ::array<unsigned long> targets;
      if (!query_targets(targets)) return false;
      for (const auto a : targets)
      {
         if (a == atom_utf8_string || a == atom_text_plain_utf8 || a == atom_string || a == atom_text)
            return true;
      }
      return false;
   }

   bool x11_clipboard::has_png()
   {
      if (owns_selection) return false;
      return has_target(atom_image_png);
   }

   bool x11_clipboard::has_file_list()
   {
      if (owns_selection) return has_owned_files;
      ::array<unsigned long> targets;
      if (!query_targets(targets)) return false;
      for (const auto a : targets)
      {
         if (a == atom_text_uri_list || a == atom_gnome_copied_files)
            return true;
      }
      return false;
   }

   bool x11_clipboard::get_text(::string & text)
   {
      if (owns_selection)
      {
         if (!has_owned_text) return false;
         text = owned_text;
         return true;
      }
      ::memory raw;
      unsigned long actual_type = None;
      unsigned long candidates[] = {atom_utf8_string, atom_text_plain_utf8, atom_string, atom_text};
      for (auto target : candidates)
      {
         if (read_selection(target, raw, actual_type) && actual_type != None)
         {
            text.assign(reinterpret_cast<const char *>(raw.data()), raw.size());
            return true;
         }
      }
      return false;
   }

   bool x11_clipboard::get_png(::memory & png)
   {
      if (owns_selection) return false;
      unsigned long actual_type = None;
      return read_selection(atom_image_png, png, actual_type) && png.size() > 0;
   }

   bool x11_clipboard::get_file_list(::string & text, bool gnome)
   {
      if (owns_selection)
      {
         if (!has_owned_files) return false;
         text = gnome ? owned_gnome_files : owned_uris;
         return text.has_character();
      }
      ::memory raw;
      unsigned long actual_type = None;
      const auto target = gnome ? atom_gnome_copied_files : atom_text_uri_list;
      if (!read_selection(target, raw, actual_type) || raw.size() == 0)
         return false;
      text.assign(reinterpret_cast<const char *>(raw.data()), raw.size());
      return true;
   }

} // namespace acme_windowing_jammy_x11
