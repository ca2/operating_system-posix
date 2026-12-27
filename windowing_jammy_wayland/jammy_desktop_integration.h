#pragma once


#include "acme/prototype/collection/string_array.h"


namespace windowing_jammy
{


   bool is_dark_mode_through_theming();
   ::string theming_ui_name();
   bool is_wallpaper_associated_with_dark_mode();

   ::string get_wallpaper(::collection::index iMonitorIndex, const ::string_array_base & straOutputNames, bool bDarkMode);
   void set_wallpaper(::collection::index iMonitorIndex, const ::scoped_string & scopedstrWallpaper, const ::string_array_base & straOutputNames, bool bDarkMode);

   ::string get_desktop_theme();
   void set_desktop_theme(const ::scoped_string & scopedstrDesktopTheme);
   void set_desktop_icon_theme(const ::scoped_string & scopedstrDesktopIconTheme);

   bool detect_dark_mode();
   void apply_dark_mode(bool bDarkMode, const ::scoped_string & scopedstrPreferredTheme);

   ::string resolve_file_icon_path(const ::scoped_string & scopedstrPath, ::i32 iSize);


} // namespace windowing_jammy
