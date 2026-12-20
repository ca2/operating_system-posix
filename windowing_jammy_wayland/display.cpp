#include "platform.h"
#include "display.h"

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
}
