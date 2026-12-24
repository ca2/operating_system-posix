#include "platform.h"
#include "display.h"
#include "runtime.h"


namespace acme_windowing_jammy_x11
{

   display::display() = default;
   display::~display() = default;

   void display::open_display()
   {
      if (!m_pacmewindowingjammyx11runtime)
      {
         m_pacmewindowingjammyx11runtime = create_newø<::acme_windowing_jammy_x11::runtime>();
      }

      _enumerate_monitors();
   }

   bool display::is_display_opened() const
   {
      return m_pacmewindowingjammyx11runtime && m_pacmewindowingjammyx11runtime->connected();
   }

   void * display::_get_x11_display()
   {
      return m_pacmewindowingjammyx11runtime ? m_pacmewindowingjammyx11runtime->display() : nullptr;
   }

   void * display::raw_x11_display()
   {
      return _get_x11_display();
   }

   ::i64 display::_get_x11_root_window()
   {
      return m_pacmewindowingjammyx11runtime ? static_cast<::i64>(m_pacmewindowingjammyx11runtime->root_window()) : 0;
   }

   void display::_enumerate_monitors()
   {
      if (!m_pacmewindowingjammyx11runtime) return;
      m_rectanglea.erase_all();
      int index = 0;
      for (const auto & o : m_pacmewindowingjammyx11runtime->outputs())
      {
         ::i32_rectangle rectangle(
            o.bounds.x, o.bounds.y,
            o.bounds.x + o.bounds.width, o.bounds.y + o.bounds.height);
         ::i32_rectangle workspace(
            o.workspace.x, o.workspace.y,
            o.workspace.x + o.workspace.width, o.workspace.y + o.workspace.height);
         if (workspace.is_empty())
            workspace = rectangle;
         _on_monitor(index++, rectangle, workspace);
      }
   }

   void display::display_send(const ::procedure & p)
   {
      m_pacmewindowingjammyx11runtime->send([p] { p(); });
   }

   void display::display_post(const ::procedure & p)
   {
      m_pacmewindowingjammyx11runtime->post([p] { p(); });
   }

   void display::destroy()
   {
      m_pacmewindowingjammyx11runtime.defer_destroy_and_release();
      ::acme::windowing::display::destroy();
   }

} // namespace acme_windowing_jammy_x11
