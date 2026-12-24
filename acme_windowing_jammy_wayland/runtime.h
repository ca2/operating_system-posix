#pragma once


//#include <cstdint>
//#include <functional>
#include <memory>
//#include <string>
//#include <vector>

struct wl_display;
struct wl_surface;

namespace acme_windowing_jammy_wayland
{

    class window_base;

    struct rectangle
    {

        int x = 0, y = 0, width = 0, height = 0;
    };


   struct output
   {

       rectangle bounds; int scale = 1; ::string name;
   };


    struct callbacks
   {
      ::function<void(int, int)> configure;
      ::function<void()> close;
      ::function<void(double, double)> motion;
      ::function<void(uint32_t, bool, double, double)> button;
      ::function<void(double, double, double)> scroll;
      ::function<void(uint32_t, uint32_t, bool, const string &, bool)> key;
      ::function<void(bool)> focus;
   };



    class runtime;




   class  runtime :
        virtual public ::particle
   {
   public:
      struct impl;
      ::pointer<impl> state;
      runtime();
      ~runtime();
      runtime(const runtime &) = delete;
      runtime &operator=(const runtime &) = delete;
      wl_display * display() const;
      ::array<output> outputs();
      ::pointer<window_base> create_window(int width, int height,
         const string & title, const string & appId, callbacks events);
      ::pointer<window_base> create_popup(window_base * parent,
         int anchor_x, int anchor_y, int width, int height, callbacks events);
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
}
