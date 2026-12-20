#pragma once

#include <string>
#include <vector>
#include <wayland-client.h>

namespace acme_windowing_jammy_wayland
{
   class clipboard
   {
   public:
      void bind_manager(wl_registry * registry, uint32_t name);
      void bind_seat(wl_seat * seat);
      void clear();
      bool publish(const ::scoped_string & text);
      bool publish_files(const ::scoped_string & uris, const ::scoped_string & gnome);
      bool has_text() const;
      bool has_png() const;
      bool has_file_list() const;
      bool read_owned_text(::string & text) const;
      bool read_owned_file_list(::string & text, bool gnome) const;
      int request_text();
      int request_png();
      int request_file_list(bool gnome);
      static bool read_text(int fd, ::string & text);
      static bool read_data(int fd, ::memory & data);

      uint32_t input_serial = 0;

   private:
      struct offer
      {
         wl_data_offer * proxy = nullptr;
         std::vector<std::string> types;

         const char * text_type() const;
         void clear();
      };

      void connect_device();
      void clear_source();
      void add_offer(wl_data_offer * proxy);
      void set_selection(wl_data_offer * proxy);
      bool offers(const char * type) const;
      bool publish(std::string text, std::string uris, std::string gnome);
      int request(const char * type);

      wl_data_device_manager * m_manager = nullptr;
      wl_seat * m_seat = nullptr;
      wl_data_device * m_device = nullptr;
      wl_data_source * m_source = nullptr;
      std::string m_text;
      std::string m_file_uris;
      std::string m_gnome_files;
      offer m_pending;
      offer m_selection;
   };
}
