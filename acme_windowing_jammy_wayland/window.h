
//
// Created by camilo on 2026-12-19 15:34 <3ThomasBorregaardSørensen!! Mummi!! bilbo!!
//

//
// Created by camilo on 31/01/2022 15:38 <3ThomasBorregaardSorensen!!
// Modified 2023-10-05 23:50
//
#pragma once


#include "acme/windowing/window.h"
#include "acme/windowing/native_surface_provider.h"
#include "acme/nano/graphics/context.h"



namespace acme_windowing_jammy_wayland
{


    class CLASS_DECL_ACME_WINDOWING_JAMMY_WAYLAND window : virtual public ::acme::windowing::window,
                                             virtual public ::acme::windowing::native_surface_provider
    {
    public:


        ::pointer<::acme_windowing_jammy_wayland::runtime> m_pacmewindowingjammywaylandruntime;
        ::pointer<::acme_windowing_jammy_wayland::window_base>  m_pacmewindowingjammywaylandwindow;
        ::pointer<::nano::graphics::context> m_pnanographicscontext;


        bool m_visible = false;
        bool m_focused = false;
        bool m_bMouseCaptured = false;
        void create_window(::enum_parallelization eparallelization) override;
        void _create_window() override;
        void destroy_window() override;
        void destroy() override;
        bool is_window() override;
        bool _is_window() override;
        void user_send(const ::procedure& procedure) override;
        void user_post(const ::procedure& procedure) override;
        void main_send(const ::procedure& procedure) override;
        void main_post(const ::procedure& procedure) override;
        ::acme::windowing::display* get_display() override;
        void show_window(::user_interface::enum_show_window state) override;
        void set_window_text(const ::scoped_string& title) override;
        bool is_active_window() override;
        void set_mouse_capture() override;
        bool has_mouse_capture() override;
        bool is_mouse_captured() override;
        void release_mouse_capture() override;
        bool defer_perform_entire_reposition_process(::user::mouse* pmouse) override;
        void redraw() override;
        void redraw_window(const ::i32_rectangle* prectangle, void* pHRGN, ::i32 iRedrawFlags) override;
        void window_invalidate_rect(const ::i32_rectangle* prectangle, bool bErase) override;
        void update_window() override;
        void* native_wayland_surface() override;
        void acquire_external_presentation() override;
        void release_external_presentation() override;
        bool native_surface_configured() const override;
        void set_size_unlocked(const ::i32_size& size) override;
        virtual void _update_micro_window();
        virtual void native_configure(int width, int height);
        virtual void native_close();
        virtual void native_motion(double x, double y);
        virtual void native_button(uint32_t button, bool pressed, double x, double y);
        virtual void native_scroll(double delta, double x, double y);
        virtual void native_key(uint32_t code, uint32_t symbol, bool pressed, const ::string& text, bool allow_text);
        virtual void native_focus(bool active);
        virtual bool should_create_as_popup(window * & parent, int & anchor_x, int & anchor_y);
    };


} // namespace acme_windowing_jammy_wayland



