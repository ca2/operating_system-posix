#pragma once

#include "acme/constant/cursor.h"


#include "_.h"


namespace acme_windowing_jammy_x11
{

   class CLASS_DECL_ACME_WINDOWING_JAMMY_X11 window_base :
      virtual public ::particle
   {
   public:
      struct impl;
      ::pointer<impl> state;

      window_base();
      ~window_base() override;

      x11_window_handle handle() const;
      void set_title(const ::string & title);
      void set_geometry(int x, int y, int width, int height, bool move, bool resize);
      void resize(int width, int height);
      void set_state(bool maximized, bool fullscreen, bool minimized);
      void activate();
      void set_tool_window(bool tool);
      void set_skip_taskbar(bool skip);
      void set_owner(window_base * owner);
      void hide();
      void show();
      void detach_events();
      void acquire_external_presentation();
      void release_external_presentation();
      bool present(const void * pixels, int width, int height, int stride);
      void start_move();
      void set_cursor(enum_cursor cursor);
      void start_resize(uint32_t edges);
      bool configured() const;

   private:
      friend class runtime;
      explicit window_base(::pointer<impl> pimpl);
   };

} // namespace acme_windowing_jammy_x11
