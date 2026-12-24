#pragma once


#include "_.h"


namespace acme_windowing_jammy_x11
{

   class window_base;

   struct rectangle
   {
      int x = 0;
      int y = 0;
      int width = 0;
      int height = 0;
   };

   struct output
   {
      rectangle bounds;
      rectangle workspace;
      int scale = 1;
      ::string name;
   };

   struct callbacks
   {
      ::function<void(int, int, int, int)> configure;
      ::function<void()> close;
      ::function<void(double, double, double, double)> motion;
      ::function<void(uint32_t, bool, double, double, double, double)> button;
      ::function<void(double, double, double, double, double)> scroll;
      ::function<void(uint32_t, uint32_t, bool, const ::string &, bool)> key;
      ::function<void(bool)> focus;
   };

   class CLASS_DECL_ACME_WINDOWING_JAMMY_X11 runtime :
      virtual public ::particle
   {
   public:
      struct impl;
      ::pointer<impl> state;

      runtime();
      ~runtime() override;
      runtime(const runtime &) = delete;
      runtime & operator=(const runtime &) = delete;

      _XDisplay * display() const;
      x11_window_handle root_window() const;
      ::array<output> outputs();
      bool query_pointer(int & root_x, int & root_y);
      ::pointer<window_base> create_window(int x, int y, int width, int height,
         const ::string & title, const ::string & appId, callbacks events);
      ::pointer<window_base> create_popup(window_base * parent,
         int x, int y, int width, int height, callbacks events);
      void send(::function<void()> function);
      void post(::function<void()> function);
      bool is_current() const;
      bool connected() const;

      bool set_clipboard_text(const ::scoped_string & text);
      bool get_clipboard_text(::string & text);
      bool has_clipboard_text();
      bool get_clipboard_png(::memory & png);
      bool has_clipboard_png();
      bool has_clipboard_file_list();
      bool set_clipboard_file_list(const ::scoped_string & uris, const ::scoped_string & gnome);
      bool get_clipboard_file_list(::string & text, bool gnome);
   };

} // namespace acme_windowing_jammy_x11
