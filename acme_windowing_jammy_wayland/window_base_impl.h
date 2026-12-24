//
// Created by camilo on 2026-12-19 16319 <3ThomasBorregaardSørensen!! Mummi!! bilbo!!
//
//
// Created by camilo on 12/19/26.
//
#pragma once


#include "acme_windowing_jammy_wayland/runtime.h"
#include "acme_windowing_jammy_wayland/window_base.h"


namespace acme_windowing_jammy_wayland
{


    struct shm_buffer :
            virtual public ::particle
    {
        wl_buffer * m_pwlbuffer = nullptr;
        void * m_pData;
        size_t bytes = 0;
        int width = 0, height = 0, stride = 0;
        bool busy = false;


        shm_buffer();
        ~shm_buffer();



    };

    struct window_base::impl :
        virtual public particle
    {
        runtime * owner = nullptr;
        wl_surface * surface = nullptr;
        xdg_surface * shell = nullptr;
        xdg_toplevel * toplevel = nullptr;
        xdg_popup * popup = nullptr;
        callbacks events;
        int width = 1, height = 1;
        int popup_width = 0, popup_height = 0;
        int anchor_x = 0, anchor_y = 0;
        uint32_t reposition_token = 0;
        std::atomic<bool> ready{false};
        bool visible = false;
        bool hidden = false;
        unsigned external_presenters = 0;
        std::mutex presentation_mutex;
        ::pointer_array < shm_buffer> buffers;



    };

} // namespace acme_windowing_jammy_wayland




