

//
// Created by camilo on 2026-12-19 16319 <3ThomasBorregaardSørensen!! Mummi!! bilbo!!
//

//
// Created by camilo on 10/5/23 <3ThomasBorregaardSorensen!!
// Wayland implementation incoming from windowing_wayland on 2023-10-06
//
#pragma once

#include "acme/constant/cursor.h"


#include "_.h"
//#include "windowing_system_wayland/_.h"
//#include "acme/windowing/window_base.h"

namespace acme_windowing_jammy_wayland
{


    class  window_base :
         virtual public ::particle
    {
    public:
        struct impl;
        ::pointer<impl> state;


        window_base();
        ~window_base() override;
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
        void set_cursor(enum_cursor cursor);
        void start_resize(uint32_t edges);
        void show_window_menu(int32_t x, int32_t y);
        bool configured() const;
    private:
        friend class runtime;
        explicit window_base(::pointer<impl> pimpl);
    };




} // namespace acme_windowing_jammy_wayland



