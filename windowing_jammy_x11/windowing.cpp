#include "platform.h"
#include "windowing.h"
#include "window.h"
#include "acme/platform/node.h"
#include "acme/windowing/window.h"
#include "windowing_jammy_wayland/jammy_desktop_integration.h"


namespace windowing_jammy_x11
{

   void windowing::initialize_windowing()
   {
      ::acme_windowing_jammy_x11::windowing::initialize_windowing();
   }

   void windowing::main_send(const ::procedure & procedure)
   {
      ::acme_windowing_jammy_x11::windowing::main_send(procedure);
   }

   void windowing::main_post(const ::procedure & procedure)
   {
      ::acme_windowing_jammy_x11::windowing::main_post(procedure);
   }

   void windowing::user_send(const ::procedure & procedure) { main_send(procedure); }
   void windowing::user_post(const ::procedure & procedure) { main_post(procedure); }
   void windowing::run() { ::acme_windowing_jammy_x11::windowing::run(); }
   bool windowing::has_readily_gettable_absolute_coordinates() const { return true; }

   void windowing::clear_active_window(::thread *, ::windowing::window * window)
   {
      if (::cast<::acme_windowing_jammy_x11::window> px11 = window)
      {
         px11->m_focused = false;
      }
   }

   bool windowing::defer_release_mouse_capture(::thread *, ::acme::windowing::window * window)
   {
      if (!m_pacmewindowingwindowMouseCapture || (window && m_pacmewindowingwindowMouseCapture != window))
         return false;

      m_pacmewindowingwindowMouseCapture.release();
      return true;
   }

   void windowing::add_window(::acme::windowing::window * pwindow)
   {
      if (!pwindow) return;
      std::lock_guard<std::mutex> lock(m_mutexWindows);
      m_windowaJammy.add_unique(pwindow);
   }

   void windowing::erase_window(::acme::windowing::window * pwindow)
   {
      if (!pwindow) return;
      std::lock_guard<std::mutex> lock(m_mutexWindows);
      m_windowaJammy.erase(pwindow);
   }

   void windowing::each_window(const ::function<void(::acme::windowing::window *)> & function)
   {
      ::pointer_array<::acme::windowing::window> snapshot;
      {
         std::lock_guard<std::mutex> lock(m_mutexWindows);
         snapshot = m_windowaJammy;
      }
      for (auto & pwindow : snapshot)
      {
         if (!pwindow) continue;
         try
         {
            function(pwindow);
         }
         catch (...)
         {
         }
      }
   }

   bool windowing::dark_mode()
   {
      bool bDark = ::windowing_jammy::detect_dark_mode();
      m_bDarkMode.store(bDark);
      m_bDarkModeFetched.store(true);
      return bDark;
   }

   void windowing::fetch_dark_mode()
   {
      bool bDark = ::windowing_jammy::detect_dark_mode();
      m_bDarkMode.store(bDark);
      m_bDarkModeFetched.store(true);
      set_dark_mode_time(::time::now());
      auto colorBg = bDark ? argb(255, 32, 32, 32) : argb(255, 246, 245, 244);
      on_system_dark_mode_change(bDark, colorBg);
   }

   void windowing::set_dark_mode(bool bDarkMode)
   {
      ::string strPreferred = node() ? node()->m_strTheme : ::string();
      ::windowing_jammy::apply_dark_mode(bDarkMode, strPreferred);
      m_bDarkMode.store(bDarkMode);
      m_bDarkModeFetched.store(true);
      set_dark_mode_time(::time::now());
      auto colorBg = bDarkMode ? argb(255, 32, 32, 32) : argb(255, 246, 245, 244);
      on_system_dark_mode_change(bDarkMode, colorBg);
      information() << "windowing_jammy_x11 appearance applied: " << (bDarkMode ? "dark" : "light");
   }

   ::string windowing::file_icon_path(const ::scoped_string & path, ::i32 size)
   {
      return ::windowing_jammy::resolve_file_icon_path(path, size);
   }

} // namespace windowing_jammy_x11
