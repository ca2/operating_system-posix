// created by Camilo <3CamiloSasukeThomasBorregaardSoerensen
// recreated by Camilo 2021-01-28 22:35 <3TBS, Mummi and bilbo!!
// hi5 contribution...
#pragma once


#include "windowing_posix/windowing.h"
#include "acme/prototype/collection/list.h"
#include "acme_windowing_jammy_wayland/windowing.h"
#include <atomic>
#include <mutex>

struct libinput_event;

namespace windowing_jammy_wayland
{

    class windowing :
        virtual public ::acme_windowing_jammy_wayland::windowing,
        virtual public ::windowing_posix::windowing
    {
    public:
       void initialize_windowing() override ;
       void main_send(const ::procedure & p) override ;
       void main_post(const ::procedure & p) override ;
       void user_send(const ::procedure & p) override ;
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
    };
} // namespace windowing_jammy_wayland



