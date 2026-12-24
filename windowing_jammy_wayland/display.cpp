#include "platform.h"
#include "display.h"
#include "acme_windowing_jammy_wayland/runtime.h"
#include "jammy_desktop_integration.h"
#include "acme/platform/system.h"
#include "acme/windowing/windowing.h"

namespace windowing_jammy_wayland
{
   display::display() = default;
   display::~display() = default;

   void display::open_display()
   {
      ::acme_windowing_jammy_wayland::display::open_display();
   }

   void display::destroy()
   {
      ::acme_windowing_jammy_wayland::display::destroy();
   }

   bool display::has_readily_gettable_absolute_pointer_position() const
   {
      return false;
   }

   void display::_on_monitor(::i32 index, const ::i32_rectangle & rectangle, const ::i32_rectangle & workspace)
   {
      ::windowing::display::_on_monitor(index, rectangle, workspace);
   }

   ::string_array_base display::_output_names()
   {
      ::string_array_base stra;
      if (m_pacmewindowingjammywaylandruntime)
      {
         for (const auto & o : m_pacmewindowingjammywaylandruntime->outputs())
         {
            stra.add(o.name);
         }
      }
      return stra;
   }

   bool display::is_dark_mode_through_theming()
   {
      return ::windowing_jammy::is_dark_mode_through_theming();
   }

   ::string display::theming_ui_name()
   {
      return ::windowing_jammy::theming_ui_name();
   }

   bool display::is_wallpaper_associated_with_dark_mode()
   {
      return ::windowing_jammy::is_wallpaper_associated_with_dark_mode();
   }

   ::string display::_get_wallpaper(::collection::index iScreen)
   {
      bool bDark = system() && system()->acme_windowing() ? system()->acme_windowing()->dark_mode() : false;
      return ::windowing_jammy::get_wallpaper(iScreen, _output_names(), bDark);
   }

   void display::_set_wallpaper(::collection::index iScreen, const ::scoped_string & scopedstrWallpaper)
   {
      bool bDark = system() && system()->acme_windowing() ? system()->acme_windowing()->dark_mode() : false;
      ::windowing_jammy::set_wallpaper(iScreen, scopedstrWallpaper, _output_names(), bDark);
      information() << "windowing_jammy_wayland wallpaper applied: " << scopedstrWallpaper;
   }

   string display::impl_get_desktop_theme()
   {
      return ::windowing_jammy::get_desktop_theme();
   }

   void display::impl_set_desktop_theme(const ::scoped_string & scopedstrDesktopTheme)
   {
      ::windowing_jammy::set_desktop_theme(scopedstrDesktopTheme);
   }

   void display::set_desktop_icon_theme(const ::scoped_string & scopedstrDesktopIconTheme)
   {
      ::windowing_jammy::set_desktop_icon_theme(scopedstrDesktopIconTheme);
   }
}
