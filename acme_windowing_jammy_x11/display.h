#pragma once


#include "acme/windowing/display.h"


namespace acme_windowing_jammy_x11
{

   class CLASS_DECL_ACME_WINDOWING_JAMMY_X11 display :
      virtual public ::acme::windowing::display
   {
   public:

      ::pointer<::acme_windowing_jammy_x11::runtime> m_pacmewindowingjammyx11runtime;

      display();
      ~display() override;

      void open_display() override;
      bool is_display_opened() const override;
      bool is_x11() override { return true; }
      bool is_wayland() override { return false; }
      void _enumerate_monitors() override;
      void display_send(const ::procedure & procedure) override;
      void display_post(const ::procedure & procedure) override;
      void destroy() override;
      void * _get_x11_display() override;
      void * raw_x11_display() override;
      ::i64 _get_x11_root_window() override;

   };

} // namespace acme_windowing_jammy_x11
