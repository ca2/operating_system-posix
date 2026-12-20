#include "platform.h"
#include "clipboard.h"
#include "acme/prototype/prototype/memory.h"

#include <algorithm>
#include <chrono>
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <poll.h>
#include <pthread.h>
#include <signal.h>
#include <thread>
#include <unistd.h>

namespace acme_windowing_jammy_wayland
{
   namespace
   {
      constexpr const char * text_types[] = {"text/plain;charset=utf-8", "UTF8_STRING", "text/plain"};
      constexpr const char * gnome_files = "x-special/gnome-copied-files";
      constexpr const char * uri_list = "text/uri-list";
      constexpr size_t maximum_text_size = 16 * 1024 * 1024;
      using clock = std::chrono::steady_clock;

      bool wait_for_transfer(int fd, short events, clock::time_point deadline)
      {
         for (auto now = clock::now(); now < deadline; now = clock::now())
         {
            const auto remaining = std::chrono::ceil<std::chrono::milliseconds>(deadline - now);
            pollfd descriptor{fd, events, 0};
            const auto result = poll(&descriptor, 1, static_cast<int>(remaining.count()));
            if (result >= 0)
               return result > 0 && (descriptor.revents & (events | POLLHUP));
            if (errno != EINTR)
               return false;
         }
         return false;
      }

      void send_text(int fd, std::string text)
      {
         // A receiver may close its pipe before reading the complete selection.
         sigset_t signals;
         sigemptyset(&signals);
         sigaddset(&signals, SIGPIPE);
         pthread_sigmask(SIG_BLOCK, &signals, nullptr);

         const int flags = fcntl(fd, F_GETFL);
         if (flags >= 0 && fcntl(fd, F_SETFL, flags | O_NONBLOCK) == 0)
         {
            const auto deadline = clock::now() + std::chrono::seconds(5);
            size_t written = 0;
            while (written < text.size() && wait_for_transfer(fd, POLLOUT, deadline))
            {
               const auto count = write(fd, text.data() + written, text.size() - written);
               if (count > 0)
                  written += static_cast<size_t>(count);
               else if (count == 0 || (errno != EINTR && errno != EAGAIN))
                  break;
            }
         }
         close(fd);
      }
   }

   const char * clipboard::offer::text_type() const
   {
      for (auto type : text_types)
         if (std::find(types.begin(), types.end(), type) != types.end())
            return type;
      return nullptr;
   }

   void clipboard::offer::clear()
   {
      if (proxy) wl_data_offer_destroy(proxy);
      proxy = nullptr;
      types.clear();
   }

   void clipboard::bind_manager(wl_registry * registry, uint32_t name)
   {
      if (m_manager) return;
      m_manager = static_cast<wl_data_device_manager *>(
         wl_registry_bind(registry, name, &wl_data_device_manager_interface, 1));
      connect_device();
   }

   void clipboard::bind_seat(wl_seat * seat)
   {
      m_seat = seat;
      connect_device();
   }

   void clipboard::connect_device()
   {
      if (!m_manager || !m_seat || m_device) return;
      static constexpr wl_data_device_listener listener{
         .data_offer = [](void * data, wl_data_device *, wl_data_offer * proxy) {
            static_cast<clipboard *>(data)->add_offer(proxy);
         },
         .enter = [](void * data, wl_data_device *, uint32_t, wl_surface *, wl_fixed_t, wl_fixed_t, wl_data_offer *) {
            // Drag and drop uses separate offers on the same device.
            static_cast<clipboard *>(data)->m_pending.clear();
         },
         .leave = [](void *, wl_data_device *) {},
         .motion = [](void *, wl_data_device *, uint32_t, wl_fixed_t, wl_fixed_t) {},
         .drop = [](void *, wl_data_device *) {},
         .selection = [](void * data, wl_data_device *, wl_data_offer * proxy) {
            static_cast<clipboard *>(data)->set_selection(proxy);
         },
      };
      m_device = wl_data_device_manager_get_data_device(m_manager, m_seat);
      wl_data_device_add_listener(m_device, &listener, this);
   }

   void clipboard::add_offer(wl_data_offer * proxy)
   {
      static constexpr wl_data_offer_listener listener{
         .offer = [](void * data, wl_data_offer *, const char * type) {
            static_cast<offer *>(data)->types.emplace_back(type);
         },
         .source_actions = [](void *, wl_data_offer *, uint32_t) {},
         .action = [](void *, wl_data_offer *, uint32_t) {},
      };
      m_pending.clear();
      m_pending.proxy = proxy;
      wl_data_offer_add_listener(proxy, &listener, &m_pending);
   }

   void clipboard::set_selection(wl_data_offer * proxy)
   {
      if (proxy && m_selection.proxy == proxy) return;
      m_selection.clear();
      if (proxy && m_pending.proxy == proxy)
      {
         m_selection.proxy = proxy;
         m_selection.types.swap(m_pending.types);
         m_pending.proxy = nullptr;
         wl_data_offer_set_user_data(proxy, &m_selection);
      }
   }

   void clipboard::clear_source()
   {
      if (m_source) wl_data_source_destroy(m_source);
      m_source = nullptr;
      m_text.clear();
      m_file_uris.clear();
      m_gnome_files.clear();
   }

   void clipboard::clear()
   {
      clear_source();
      m_selection.clear();
      m_pending.clear();
      if (m_device) wl_data_device_destroy(m_device);
      if (m_manager) wl_data_device_manager_destroy(m_manager);
      m_device = nullptr;
      m_manager = nullptr;
      m_seat = nullptr;
      input_serial = 0;
   }

   bool clipboard::publish(const ::scoped_string & text)
   {
      return publish(std::string(text.begin(), text.end()), {}, {});
   }

   bool clipboard::publish_files(const ::scoped_string & uris, const ::scoped_string & gnome)
   {
      return publish({}, std::string(uris.begin(), uris.end()), std::string(gnome.begin(), gnome.end()));
   }

   bool clipboard::publish(std::string text, std::string uris, std::string gnome)
   {
      if (!m_device || !input_serial || text.size() > maximum_text_size
         || uris.size() > maximum_text_size || gnome.size() > maximum_text_size)
         return false;

      static constexpr wl_data_source_listener listener{
         .target = [](void *, wl_data_source *, const char *) {},
         .send = [](void * data, wl_data_source *, const char * type, int fd) {
            try
            {
               const auto selection = static_cast<clipboard *>(data);
               const auto & payload = !std::strcmp(type, uri_list) ? selection->m_file_uris
                  : !std::strcmp(type, gnome_files) ? selection->m_gnome_files : selection->m_text;
               std::thread(send_text, fd, payload).detach();
            }
            catch (...)
            {
               close(fd);
            }
         },
         .cancelled = [](void * data, wl_data_source * source) {
            auto selection = static_cast<clipboard *>(data);
            if (selection->m_source == source) selection->clear_source();
         },
         .dnd_drop_performed = [](void *, wl_data_source *) {},
         .dnd_finished = [](void *, wl_data_source *) {},
         .action = [](void *, wl_data_source *, uint32_t) {},
      };

      auto source = wl_data_device_manager_create_data_source(m_manager);
      if (!source) return false;
      clear_source();
      m_source = source;
      m_text = std::move(text);
      m_file_uris = std::move(uris);
      m_gnome_files = std::move(gnome);
      wl_data_source_add_listener(m_source, &listener, this);
      if (m_file_uris.empty())
      {
         for (auto type : text_types) wl_data_source_offer(m_source, type);
      }
      else
      {
         wl_data_source_offer(m_source, uri_list);
         wl_data_source_offer(m_source, gnome_files);
      }
      wl_data_device_set_selection(m_device, m_source, input_serial);
      return true;
   }

   bool clipboard::has_text() const { return m_source ? m_file_uris.empty() : m_selection.text_type() != nullptr; }

   bool clipboard::offers(const char * type) const
   {
      return !m_source && std::find(m_selection.types.begin(), m_selection.types.end(), type)
         != m_selection.types.end();
   }

   bool clipboard::has_png() const { return offers("image/png"); }

   bool clipboard::has_file_list() const
   {
      return m_source ? !m_file_uris.empty() : offers(gnome_files) || offers(uri_list);
   }

   bool clipboard::read_owned_text(::string & text) const
   {
      if (!m_source || !m_file_uris.empty()) return false;
      text = ::string(m_text.data(), m_text.size());
      return true;
   }

   bool clipboard::read_owned_file_list(::string & text, bool gnome) const
   {
      if (!m_source || m_file_uris.empty()) return false;
      const auto & payload = gnome ? m_gnome_files : m_file_uris;
      text = ::string(payload.data(), payload.size());
      return true;
   }

   int clipboard::request_text()
   {
      return m_source ? -1 : request(m_selection.text_type());
   }

   int clipboard::request_png()
   {
      return has_png() ? request("image/png") : -1;
   }

   int clipboard::request_file_list(bool gnome)
   {
      const auto type = gnome ? gnome_files : uri_list;
      return offers(type) ? request(type) : -1;
   }

   int clipboard::request(const char * type)
   {
      int descriptors[2];
      if (!type || pipe2(descriptors, O_CLOEXEC) != 0) return -1;

      wl_data_offer_receive(m_selection.proxy, type, descriptors[1]);
      close(descriptors[1]);
      return descriptors[0];
   }

   bool clipboard::read_text(int fd, ::string & text)
   {
      ::memory data;
      if (!read_data(fd, data)) return false;
      text = data.has_data() ? ::string(reinterpret_cast<const char *>(data.data()), data.size()) : ::string{};
      return true;
   }

   bool clipboard::read_data(int fd, ::memory & data)
   {
      ::memory received;
      char buffer[4096];
      const auto deadline = clock::now() + std::chrono::seconds(5);
      while (wait_for_transfer(fd, POLLIN, deadline))
      {
         const auto count = read(fd, buffer, sizeof(buffer));
         if (count == 0)
         {
            close(fd);
            data = ::transfer(received);
            return true;
         }
         if (count < 0 && errno == EINTR) continue;
         if (count < 0 || static_cast<size_t>(received.size() + count) > maximum_text_size) break;
         received.append(buffer, count);
      }
      close(fd);
      return false;
   }
}
