#pragma once


#include "_.h"


namespace acme_windowing_jammy_x11
{

   struct x11_clipboard
   {
      _XDisplay * display = nullptr;
      x11_window_handle window = 0;

      unsigned long atom_clipboard = 0;
      unsigned long atom_targets = 0;
      unsigned long atom_utf8_string = 0;
      unsigned long atom_string = 0;
      unsigned long atom_text = 0;
      unsigned long atom_text_plain_utf8 = 0;
      unsigned long atom_text_uri_list = 0;
      unsigned long atom_gnome_copied_files = 0;
      unsigned long atom_image_png = 0;
      unsigned long atom_incr = 0;
      unsigned long atom_selection_prop = 0;

      bool owns_selection = false;
      bool has_owned_text = false;
      bool has_owned_files = false;
      ::string owned_text;
      ::string owned_uris;
      ::string owned_gnome_files;

      void initialize(_XDisplay * dpy, x11_window_handle root);
      void clear();
      void handle_selection_request(void * xevent);
      void handle_selection_clear();

      bool set_text(const ::scoped_string & text);
      bool set_file_list(const ::scoped_string & uris, const ::scoped_string & gnome);
      bool has_target(unsigned long target_atom);
      bool has_text();
      bool has_png();
      bool has_file_list();
      bool get_text(::string & text);
      bool get_png(::memory & png);
      bool get_file_list(::string & text, bool gnome);

   private:
      bool read_selection(unsigned long target_atom, ::memory & data, unsigned long & actual_type);
      bool query_targets(::array<unsigned long> & targets);
   };

} // namespace acme_windowing_jammy_x11
