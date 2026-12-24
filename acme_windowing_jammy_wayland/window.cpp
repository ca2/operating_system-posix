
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
#include "acme/graphics/image/pixmap.h"
#include "acme/nano/nano.h"
#include "acme/nano/graphics/context.h"
#include "acme/operating_system/desktop_application_id.h"
#include "acme/prototype/geometry2d/_text_stream.h"
#include "acme/user/micro/dialog.h"
#include "acme/user/micro/elemental.h"
#include "acme/user/micro/main_window.h"
#include "acme/user/micro/theme.h"
#include "acme/user/user/interaction.h"
#include "acme/user/user/mouse.h"
#include "acme/windowing/windowing.h"
#include "acme/platform/node.h"
#include "acme/platform/system.h"
#include "runtime.h"
#include <linux/input-event-codes.h>
#include <xkbcommon/xkbcommon.h>
#include <xkbcommon/xkbcommon-keysyms.h>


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
        ::acme_windowing_jammy_wayland::callbacks events;
        events.configure = [this](int w, int h) { native_configure(w, h); };
        events.close = [this] { native_close(); };
        events.motion = [this](double x, double y) { native_motion(x, y); };
        events.button = [this](uint32_t b, bool down, double x, double y) { native_button(b, down, x, y); };
        events.scroll = [this](double delta, double x, double y) { native_scroll(delta, x, y); };
        events.key = [this](uint32_t code, uint32_t symbol, bool down, const ::string & text, bool allow_text) { native_key(code, symbol, down, text, allow_text); };
        events.focus = [this](bool active) { native_focus(active); };
        window * parentWindow = nullptr;
        int anchorX = 0, anchorY = 0;
        if (should_create_as_popup(parentWindow, anchorX, anchorY) && parentWindow && parentWindow->m_pacmewindowingjammywaylandwindow)
        {
            m_pointWindow = {};
            auto size = m_sizeWindow;
            if (size.is_empty()) size = {200, 200};
            m_sizeWindow = size;
            m_pacmewindowingjammywaylandwindow = m_pacmewindowingjammywaylandruntime->create_popup(
                parentWindow->m_pacmewindowingjammywaylandwindow, anchorX, anchorY, size.cx, size.cy, std::move(events));
        }
        else
        {
            m_pointWindow = {}; // Wayland does not disclose compositor-global placement.
            auto size = m_sizeWindow;
            if (size.is_empty()) size = {640, 480};
            m_sizeWindow = size;
            ::string title;
            if (::cast<::micro::dialog> pdialog = m_pacmeuserinteraction)
                title = pdialog->dialog_title();
            if (title.is_empty())
            {
                if (::cast<::micro::main_window> pmain = m_pacmeuserinteraction)
                    title = pmain->get_title();
            }
            if (title.is_empty() && m_pacmeuserinteraction)
                title = m_pacmeuserinteraction->get_window_text();
            if (title.is_empty()) title = application()->m_strAppName;
            if (title.is_empty()) title = application()->m_strAppId;
            const ::string appId = ::freedesktop::desktop_application_id(application()->m_strAppId);
            m_pacmewindowingjammywaylandwindow = m_pacmewindowingjammywaylandruntime->create_window(size.cx, size.cy, title.c_str(), appId.c_str(), std::move(events));
        }
        m_visible = true;
        if (::cast<::micro::elemental>(m_pacmeuserinteraction))
        {
            on_window_create(nullptr);
            _update_micro_window();
        }
    }
    void window::destroy_window()
    {
        m_visible = false;
        m_bMouseCaptured = false;
        auto pnative = ::transfer(m_pacmewindowingjammywaylandwindow);
        auto pctx = ::transfer(m_pnanographicscontext);
        if (pnative)
        {
            auto pruntime = m_pacmewindowingjammywaylandruntime;
            auto cleanup = [pnative, pctx]() mutable {
                pnative->detach_events();
                pnative->hide();
                pnative.release();
                pctx.defer_destroy_and_release();
            };
            if (pruntime && pruntime->is_current())
                pruntime->post(std::move(cleanup));
            else
                cleanup();
        }
        else
        {
            pctx.defer_destroy_and_release();
        }
    }
    void window::destroy() { destroy_window(); ::acme::windowing::window::destroy(); }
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
        if (m_visible)
        {
            m_pacmewindowingjammywaylandwindow->show();
            if (::cast<::micro::elemental>(m_pacmeuserinteraction))
            {
                ::pointer<window> hold(this);
                main_post([hold] { hold->_update_micro_window(); });
            }
        }
        else
        {
            m_pacmewindowingjammywaylandwindow->hide();
        }
    }
    void window::set_window_text(const ::scoped_string & title)
    {
        if (m_pacmewindowingjammywaylandwindow)
            m_pacmewindowingjammywaylandwindow->set_title(::string(title));
    }
    bool window::is_active_window() { return m_focused; }
    void window::set_mouse_capture() { m_bMouseCaptured = true; }
    bool window::has_mouse_capture() { return m_bMouseCaptured; }
    bool window::is_mouse_captured() { return m_bMouseCaptured; }
    void window::release_mouse_capture() { m_bMouseCaptured = false; }
    bool window::defer_perform_entire_reposition_process(::user::mouse *)
    {
        if (!m_pacmewindowingjammywaylandwindow) return false;
        m_bMouseCaptured = false;
        m_pacmeuserinteractionMouseCapture.release();
        m_pacmewindowingjammywaylandwindow->start_move();
        return true;
    }
    void window::_update_micro_window()
    {
        if (!m_visible || !m_pacmewindowingjammywaylandwindow) return;
        ::pointer<::micro::elemental> pelemental = m_pacmeuserinteraction;
        if (!pelemental) return;
        if (m_sizeWindow.cx <= 0 || m_sizeWindow.cy <= 0) return;

        if (!m_pnanographicscontext)
        {
            system()->nano()->graphics();
            constructø(m_pnanographicscontext);
            m_pnanographicscontext->create(m_sizeWindow);
        }
        else if (m_pnanographicscontext->m_size != m_sizeWindow)
        {
            m_pnanographicscontext->create(m_sizeWindow);
        }

        m_pnanographicscontext->on_begin_draw();
        if (auto ptheme = pelemental->micro_theme())
        {
            m_pnanographicscontext->clear(ptheme->m_colorWindow);
        }
        pelemental->_on_draw(m_pnanographicscontext);
        m_pnanographicscontext->on_end_draw();

        auto pixmap = m_pnanographicscontext->pixmap();
        const void * pdata = pixmap.m_pimage32Raw ? pixmap.m_pimage32Raw : pixmap.data();
        const int w = pixmap.m_sizeRaw.cx > 0 ? pixmap.m_sizeRaw.cx : pixmap.width();
        const int h = pixmap.m_sizeRaw.cy > 0 ? pixmap.m_sizeRaw.cy : pixmap.height();
        if (pdata && w > 0 && h > 0 && pixmap.m_iScan > 0 && m_pacmewindowingjammywaylandwindow)
        {
            m_pacmewindowingjammywaylandwindow->present(pdata, w, h, pixmap.m_iScan);
        }
    }
    void window::redraw()
    {
        if (!m_visible || !m_pacmewindowingjammywaylandwindow) return;
        if (!::cast<::micro::elemental>(m_pacmeuserinteraction)) return;
        ::pointer<window> hold(this);
        main_post([hold] { hold->_update_micro_window(); });
    }
    void window::redraw_window(const ::i32_rectangle *, void *, ::i32) { redraw(); }
    void window::window_invalidate_rect(const ::i32_rectangle *, bool) { redraw(); }
    void window::update_window() { redraw(); }
    void window::set_size_unlocked(const ::i32_size & size) { m_sizeWindow = size; if (m_pacmewindowingjammywaylandwindow) m_pacmewindowingjammywaylandwindow->resize(size.cx, size.cy); }
    void window::native_configure(int width, int height)
    {
        m_sizeWindow = {width, height};
        ::pointer<window> hold(this);
        ::pointer<::micro::elemental> pelemental = m_pacmeuserinteraction;
        if (pelemental && width > 0 && height > 0)
        {
            pelemental->on_window_size(m_sizeWindow);
            _update_micro_window();
        }
    }
    void window::native_close()
    {
        ::pointer<window> hold(this);
        if (::pointer<::micro::elemental> pelemental = m_pacmeuserinteraction)
        {
            pelemental->on_window_close();
        }
        else if (m_pacmeuserinteraction)
        {
            m_pacmeuserinteraction->post_message(::user::e_message_close);
        }
    }
    void window::native_motion(double x, double y)
    {
        if (!m_visible) return;
        ::pointer<window> hold(this);
        ::pointer<::micro::elemental> pelemental = m_pacmeuserinteraction;
        if (!pelemental) return;

        auto pmouse = create_newø<::user::mouse>();
        pmouse->m_pointHost = {int(x), int(y)};
        pmouse->m_pointAbsolute = pmouse->m_pointHost;
        pelemental->fore_on_mouse_move(pmouse);
        if (!pmouse->m_bRet)
        {
            pelemental->back_on_mouse_move(pmouse);
        }
    }
    void window::native_button(uint32_t button, bool pressed, double x, double y)
    {
        if (!m_visible) return;
        ::pointer<window> hold(this);
        ::pointer<::micro::elemental> pelemental = m_pacmeuserinteraction;
        if (!pelemental) return;

        auto pmouse = create_newø<::user::mouse>();
        pmouse->m_pointHost = {int(x), int(y)};
        pmouse->m_pointAbsolute = pmouse->m_pointHost;

        if (button == BTN_LEFT)
        {
            if (pressed)
            {
                pelemental->fore_on_left_button_down(pmouse);
                if (!pmouse->m_bRet) pelemental->back_on_left_button_down(pmouse);
                if (m_visible && m_pacmewindowingjammywaylandwindow) _update_micro_window();
            }
            else
            {
                pelemental->fore_on_left_button_up(pmouse);
                if (!pmouse->m_bRet) pelemental->back_on_left_button_up(pmouse);
            }
        }
        else if (button == BTN_RIGHT)
        {
            if (pressed)
            {
                pelemental->fore_on_right_button_down(pmouse);
                if (!pmouse->m_bRet) pelemental->back_on_right_button_down(pmouse);
            }
            else
            {
                pelemental->fore_on_right_button_up(pmouse);
                if (!pmouse->m_bRet) pelemental->back_on_right_button_up(pmouse);
            }
        }
    }
    void window::native_scroll(double, double, double) {}
    void window::native_key(uint32_t, uint32_t symbol, bool pressed, const ::string &, bool allow_text)
    {
        if (!pressed || !m_visible) return;
        ::pointer<window> hold(this);
        ::pointer<::micro::elemental> pelemental = m_pacmeuserinteraction;
        if (!pelemental) return;

        if (symbol == XKB_KEY_Escape)
        {
            native_close();
            return;
        }

        if (symbol == XKB_KEY_Tab && pelemental->m_pacmeuserinteractionaChildren)
        {
            ::pointer_array<::acme::user::interaction> focusables;
            for (auto & pchild : *pelemental->m_pacmeuserinteractionaChildren)
            {
                if (pchild && pchild->is_keyboard_focusable())
                    focusables.add(pchild);
            }
            if (focusables.has_element())
            {
                auto idx = focusables.find_first(m_pacmeuserinteractionKeyboardFocus);
                idx = (idx < 0) ? 0 : ((idx + 1) % focusables.size());
                m_pacmeuserinteractionKeyboardFocus = focusables[idx];
                _update_micro_window();
            }
            return;
        }

        ::i32 iChar = 0;
        if (symbol == XKB_KEY_Return || symbol == XKB_KEY_KP_Enter)
            iChar = '\r';
        else if (symbol == XKB_KEY_space)
            iChar = ' ';
        else if (allow_text)
            iChar = static_cast<::i32>(xkb_keysym_to_utf32(symbol));

        if (!iChar) return;

        if (::pointer<::micro::elemental> pfocus = m_pacmeuserinteractionKeyboardFocus)
        {
            pfocus->on_char(iChar);
        }
        else
        {
            pelemental->on_char(iChar);
        }
    }
    void window::native_focus(bool active)
    {
        m_focused = active;
        if (m_visible && ::cast<::micro::elemental>(m_pacmeuserinteraction))
        {
            _update_micro_window();
        }
    }
    bool window::should_create_as_popup(window * &, int &, int &) { return false; }



} // namespace acme_windowing_jammy_wayland





