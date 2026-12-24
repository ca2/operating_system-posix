
//
// Created by camilo on 2026-12-19 15:37 <3ThomasBorregaardSørensen!! Mummi!! bilbo!!
//

//
// Created by camilo on 31/01/2022 15:37 <3ThomasBorregaardSorensen!!
// Modified 2023-10-05 23:50
//
#include "platform.h"
#include "window.h"
#include "display.h"
#include "window_base.h"
#include "acme/operating_system/desktop_application_id.h"

//#include "acme/operating_system/cairo/nano/user/device.h"
#include "acme/prototype/geometry2d/_text_stream.h"
#include "acme/user/user/interaction.h"
#include "acme/user/user/mouse.h"
//#include "acme/user/micro/child.h"
//#include "acme/user/micro/window.h"
#include "acme/windowing/windowing.h"
#include "acme/platform/node.h"
#include "acme/platform/system.h"
#include "runtime.h"
#include <linux/input.h> // for BTN_LEFT
//#include <X11/Xatom.h>
//#include <xkbcommon/xkbcommon.h>
//#include <X11/XKBlib.h>
//#include <X11/Xutil.h>
//#include <cairo/cairo-xlib.h>


namespace acme_windowing_jammy_wayland
{


    ::acme::windowing::display * window::get_display()
    {

        return system()->acme_windowing()->acme_display();

    }

    void window::create_window(::enum_parallelization) { main_send([this] { _create_window(); }); }
    void window::_create_window()
    {
        ::cast<::acme_windowing_jammy_wayland::display> pdisplay = get_display();
        if (!pdisplay) throw ::exception(error_wrong_type);
        m_pacmewindowingjammywaylandruntime = pdisplay->m_pacmewindowingjammywaylandruntime;
        m_pointWindow = {}; // Wayland does not disclose compositor-global placement.
        auto size = m_sizeWindow;
        if (size.is_empty()) size = {640, 480};
        ::acme_windowing_jammy_wayland::callbacks events;
        events.configure = [this](int w, int h) { native_configure(w, h); };
        events.close = [this] { native_close(); };
        events.motion = [this](double x, double y) { native_motion(x, y); };
        events.button = [this](uint32_t b, bool down, double x, double y) { native_button(b, down, x, y); };
        events.scroll = [this](double delta) { native_scroll(delta); };
        events.key = [this](uint32_t code, uint32_t symbol, bool down, const ::string & text, bool allow_text) { native_key(code, symbol, down, text, allow_text); };
        events.focus = [this](bool active) { native_focus(active); };
        ::string title = m_pacmeuserinteraction ? m_pacmeuserinteraction->get_window_text() : "";
        if (title.is_empty()) title = application()->m_strAppName;
        if (title.is_empty()) title = application()->m_strAppId;
        const ::string appId = ::freedesktop::desktop_application_id(application()->m_strAppId);
        m_pacmewindowingjammywaylandwindow = m_pacmewindowingjammywaylandruntime->create_window(size.cx, size.cy, title.c_str(), appId.c_str(), std::move(events));
        m_visible = true;
    }
    void window::destroy() { m_visible = false; if (m_pacmewindowingjammywaylandwindow) m_pacmewindowingjammywaylandwindow->detach_events(); ::acme::windowing::window::destroy(); }
    bool window::is_window() { return bool(m_pacmewindowingjammywaylandwindow); }
    bool window::_is_window() { return is_window(); }
    void * window::native_wayland_surface() { return m_pacmewindowingjammywaylandwindow ? m_pacmewindowingjammywaylandwindow->surface() : nullptr; }


    void window::acquire_external_presentation()
    {

        if (m_pacmewindowingjammywaylandwindow) m_pacmewindowingjammywaylandwindow->acquire_external_presentation();
    }
    void window::release_external_presentation()

    { if (m_pacmewindowingjammywaylandwindow) m_pacmewindowingjammywaylandwindow->release_external_presentation(); }



    bool window::native_surface_configured() const
    {
        return m_pacmewindowingjammywaylandwindow && m_pacmewindowingjammywaylandwindow->configured();

    }

    void window::main_send(const ::procedure & p) { get_display()->display_send(p); }
    void window::main_post(const ::procedure & p) { get_display()->display_post(p); }
    void window::user_send(const ::procedure & p) { main_send(p); }
    void window::user_post(const ::procedure & p) { main_post(p); }
    void window::show_window(::user_interface::enum_show_window state)
    {
        m_visible = state != ::user_interface::e_show_window_hide;
        if (!m_pacmewindowingjammywaylandwindow) return;
        if (m_visible) m_pacmewindowingjammywaylandwindow->show(); else m_pacmewindowingjammywaylandwindow->hide();
    }
    void window::set_size_unlocked(const ::i32_size & size) { m_sizeWindow = size; if (m_pacmewindowingjammywaylandwindow) m_pacmewindowingjammywaylandwindow->resize(size.cx, size.cy); }
    void window::native_configure(int width, int height) { m_sizeWindow = {width, height}; }
    void window::native_close() { if (m_pacmeuserinteraction) m_pacmeuserinteraction->post_message(::user::e_message_close); }
    void window::native_motion(double, double) {}
    void window::native_button(uint32_t, bool, double, double) {}
    void window::native_scroll(double) {}
    void window::native_key(uint32_t, uint32_t, bool, const ::string &, bool) {}
    void window::native_focus(bool active) { m_focused = active; }



} // namespace acme_windowing_jammy_wayland





