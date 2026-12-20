#pragma once


//#include <cstdint>
//#include <functional>
#include <memory>
//#include <string>
//#include <vector>

struct wl_display;
struct wl_surface;

namespace acme_jammy_wayland
{
   struct rectangle { int x = 0, y = 0, width = 0, height = 0; };
   struct output { rectangle bounds; int scale = 1; ::string name; };
   struct callbacks
   {
      ::function<void(int, int)> configure;
      ::function<void()> close;
      ::function<void(double, double)> motion;
      ::function<void(uint32_t, bool, double, double)> button;
      ::function<void(double)> scroll;
      ::function<void(uint32_t, uint32_t, bool, const string &)> key;
      ::function<void(bool)> focus;
   };



    class jammy_runtime;



   class  window :
        virtual public ::particle
   {
   public:


       struct impl;
      ::pointer<impl> state;


      ~window();
      wl_surface * surface() const;
      void set_title(const string & title);
      void resize(int width, int height);
      void set_state(bool maximized, bool fullscreen, bool minimized);
      void hide();
      void show();
      void detach_events();
      void acquire_external_presentation();
      void release_external_presentation();
      // False means backpressure, an unconfigured surface, or external ownership.
      bool present(const void * pixels, int width, int height, int stride);
      void start_move();
      void start_resize(uint32_t edges);
      bool configured() const;
   private:
      friend class jammy_runtime;
      explicit window(::pointer<impl> state);
   };




   class  jammy_runtime :
        virtual public ::particle
   {
   public:
      struct impl;
      ::pointer<impl> state;
      jammy_runtime();
      ~jammy_runtime();
      jammy_runtime(const jammy_runtime &) = delete;
      jammy_runtime &operator=(const jammy_runtime &) = delete;
      wl_display * display() const;
      ::pointer_array<output> outputs();
      ::pointer<window> create_window(int width, int height,
         const string & title, const string & appId, callbacks events);
      void send(::function<void()> function);
      void post(::function<void()> function);
      bool is_current() const;
      bool connected() const;
   };
}
