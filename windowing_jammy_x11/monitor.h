#pragma once


#include "aura/windowing/monitor.h"


namespace windowing_jammy_x11
{

   class native_monitor : virtual public ::windowing::monitor
   {
   public:
      void initialize_monitor(::windowing::display *, int index) override
      {
         m_iIndex = index;
      }

      ::i32_rectangle monitor_rectangle() override { return m_rectangle; }
      ::i32_rectangle workspace_rectangle() override { return m_rectangleWorkspace; }
   };

} // namespace windowing_jammy_x11
