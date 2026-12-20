//
// Created by camilo on 2026-12-19 15:29 <3ThomasBorregaardSørensen!! Mummi!! bilbo!!
//
#include "platform.h"
#include "display.h"
#include "runtime.h"
#include "acme/platform/system.h"
#include "acme/platform/application.h"
#include "acme/operating_system/desktop_application_id.h"
#include "acme/user/user/interaction.h"
#include "acme/constant/windowing2.h"
//#include <thread>
//#include <chrono>


namespace acme_windowing_jammy_wayland
{


    display::display()
    {


    }


    display::~display()
    {



    }

    void display::open_display()
   {
      if (!m_pacmewindowingjammywaylandruntime)
      {
          m_pacmewindowingjammywaylandruntime = create_newø<::acme_windowing_jammy_wayland::runtime>();
      }

      _enumerate_monitors();
   }
   bool display::is_display_opened() const { return m_pacmewindowingjammywaylandruntime && m_pacmewindowingjammywaylandruntime->connected(); }
   void * display::native_wayland_display() { return m_pacmewindowingjammywaylandruntime ? m_pacmewindowingjammywaylandruntime->display() : nullptr; }
   void display::_enumerate_monitors()
   {
      if (!m_pacmewindowingjammywaylandruntime) return;
      m_rectanglea.erase_all();
      int index = 0;
      for (const auto & o : m_pacmewindowingjammywaylandruntime->outputs())
      {
         ::i32_rectangle rectangle(o.bounds.x, o.bounds.y, o.bounds.x + o.bounds.width, o.bounds.y + o.bounds.height);
         _on_monitor(index++, rectangle, rectangle);
      }
   }
   void display::display_send(const ::procedure & p) { m_pacmewindowingjammywaylandruntime->send([p] { p(); }); }
   void display::display_post(const ::procedure & p) { m_pacmewindowingjammywaylandruntime->post([p] { p(); }); }
   void display::destroy()
   {
       m_pacmewindowingjammywaylandruntime.defer_destroy_and_release();

       ::acme::windowing::display::destroy();

   }


} // namespace acme_windowing_jammy_wayland
