#pragma once


#include "windowing_posix/windowing.h"
#include "acme_windowing_jammy_x11/windowing.h"
#include "acme/windowing/file_icon_provider.h"
#include <atomic>
#include <mutex>


namespace windowing_jammy_x11
{

   class windowing :
      virtual public ::acme_windowing_jammy_x11::windowing,
      virtual public ::windowing_posix::windowing,
      public ::acme::windowing::file_icon_provider
   {
   public:
      void initialize_windowing() override;
      void main_send(const ::procedure & p) override;
      void main_post(const ::procedure & p) override;
      void user_send(const ::procedure & p) override;
      void user_post(const ::procedure & p) override;
      void run() override;
      bool has_readily_gettable_absolute_coordinates() const override;
      void clear_active_window(::thread * thread, ::windowing::window * window) override;
      bool defer_release_mouse_capture(::thread * thread, ::acme::windowing::window * window) override;

      std::atomic<bool> m_bDarkMode{false};
      std::atomic<bool> m_bDarkModeFetched{false};
      std::mutex m_mutexWindows;
      ::pointer_array<::acme::windowing::window> m_windowaJammy;
      void add_window(::acme::windowing::window * pwindow) override;
      void erase_window(::acme::windowing::window * pwindow) override;
      void each_window(const ::function<void(::acme::windowing::window *)> & function) override;
      bool dark_mode() override;
      void fetch_dark_mode() override;
      void set_dark_mode(bool bDarkMode) override;
      ::string file_icon_path(const ::scoped_string & path, ::i32 size) override;
   };

} // namespace windowing_jammy_x11
