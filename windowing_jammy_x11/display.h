#pragma once


#include "acme_windowing_jammy_x11/display.h"
#include "aura/windowing/display.h"


namespace windowing_jammy_x11
{

   class display :
      virtual public ::acme_windowing_jammy_x11::display,
      virtual public ::windowing::display
   {
   public:

      display();
      ~display() override;

      void open_display() override;
      void destroy() override;
      void * _get_x11_display() override { return ::acme_windowing_jammy_x11::display::_get_x11_display(); }
      void * raw_x11_display() override { return ::acme_windowing_jammy_x11::display::raw_x11_display(); }
      ::i64 _get_x11_root_window() override { return ::acme_windowing_jammy_x11::display::_get_x11_root_window(); }
      bool has_readily_gettable_absolute_pointer_position() const override;
      ::i32_point _get_mouse_cursor_position() override;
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

} // namespace windowing_jammy_x11
