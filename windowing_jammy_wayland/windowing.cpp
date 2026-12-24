#include "platform.h"
#include "windowing.h"
#include "acme/windowing/window.h"

namespace windowing_jammy_wayland
{
   void windowing::initialize_windowing()
   {
      ::acme_windowing_jammy_wayland::windowing::initialize_windowing();
   }

   void windowing::main_send(const ::procedure & procedure)
   {
      ::acme_windowing_jammy_wayland::windowing::main_send(procedure);
   }

   void windowing::main_post(const ::procedure & procedure)
   {
      ::acme_windowing_jammy_wayland::windowing::main_post(procedure);
   }

   void windowing::user_send(const ::procedure & procedure) { main_send(procedure); }
   void windowing::user_post(const ::procedure & procedure) { main_post(procedure); }
   void windowing::run() { ::acme_windowing_jammy_wayland::windowing::run(); }
   bool windowing::has_readily_gettable_absolute_coordinates() const { return false; }

   bool windowing::defer_release_mouse_capture(::thread *, ::acme::windowing::window * window)
   {
      if (!m_pacmewindowingwindowMouseCapture || (window && m_pacmewindowingwindowMouseCapture != window))
         return false;

      m_pacmewindowingwindowMouseCapture.release();
      return true;
   }
}
