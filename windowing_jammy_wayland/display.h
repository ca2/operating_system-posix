// created by Camilo <3CamiloSasukeThomasBorregaardSoerensen
// recreated by Camilo 2021-01-28 22:20 <3TBS, Mummi and bilbo!!
// hi5 contribution...
#pragma once


#define WINDOWING_X11_DISPLAY_MEMBER


//#include "acme/operating_system/x11/nano/event_listener.h"
//#include "acme/operating_system/x11/nano/display.h"
#include "acme_windowing_jammy_wayland/display.h"
#include "aura/windowing/display.h"

//#include "_x11.h"



namespace windowing_jammy_wayland
{

    class display : virtual public ::acme_windowing_jammy_wayland::display, virtual public ::windowing::display
    {
    public:


        display();
        ~display() override;

        void open_display() override ;
        void destroy() override;
        bool has_readily_gettable_absolute_pointer_position() const override ;
        void _on_monitor(::i32 i, const ::i32_rectangle & r, const ::i32_rectangle & w) override;

        bool is_dark_mode_through_theming() override;
        ::string theming_ui_name() override;
        bool is_wallpaper_associated_with_dark_mode() override;
        ::string _get_wallpaper(::collection::index iScreen) override;
        void _set_wallpaper(::collection::index iScreen, const ::scoped_string & scopedstrWallpaper) override;
        string impl_get_desktop_theme() override;
        void impl_set_desktop_theme(const ::scoped_string & scopedstrDesktopTheme) override;
        void set_desktop_icon_theme(const ::scoped_string & scopedstrDesktopIconTheme) override;

        ::string_array_base _output_names();

    };


} // namespace windowing_jammy_wayland



