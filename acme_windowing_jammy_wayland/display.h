//
// Created by camilo on 2026-12-19 15:28 <3ThomasBorregaardSørensen!! Mummi!! bilbo!!
//
#pragma once


#include "acme/windowing/display.h"


namespace acme_windowing_jammy_wayland
{



    class CLASS_DECL_ACME_WINDOWING_JAMMY_WAYLAND display :
        virtual public ::acme::windowing::display
    {
    public:



        ::pointer<::acme_windowing_jammy_wayland::runtime> m_pacmewindowingjammywaylandruntime;


        display();
        ~display() override;


        void open_display() override;
        bool is_display_opened() const override;
        bool is_wayland() override { return true; }
        void _enumerate_monitors() override;
        void display_send(const ::procedure& procedure) override;
        void display_post(const ::procedure& procedure) override;
        void destroy() override;
        void* native_wayland_display() override;



    };


} // namespace acme_windowing_jammy_wayland


