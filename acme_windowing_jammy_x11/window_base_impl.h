#pragma once


#include "acme_windowing_jammy_x11/runtime.h"
#include "acme_windowing_jammy_x11/window_base.h"
#include "acme/prototype/prototype/memory.h"

#include <atomic>


namespace acme_windowing_jammy_x11
{

   struct window_base::impl :
      virtual public ::particle
   {
      runtime * display = nullptr;
      x11_window_handle xwindow = 0;
      void * gc = nullptr;
      callbacks events;

      int x = 0;
      int y = 0;
      int width = 0;
      int height = 0;

      bool is_popup = false;
      bool visible = false;
      bool configured = false;
      bool focused = false;
      bool maximized = false;
      bool fullscreen = false;
      bool minimized = false;
      std::atomic<bool> ready{true};
      std::atomic<bool> external_presentation{false};

      ::memory last_frame;
      int last_frame_width = 0;
      int last_frame_height = 0;
      int last_frame_stride = 0;

      unsigned int cursor_shape = 0;

      ~impl() override;

      void blit_pixels(const void * pixels, int w, int h, int stride);
      void blit_cached_frame();
   };

} // namespace acme_windowing_jammy_x11
