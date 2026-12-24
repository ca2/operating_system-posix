#pragma once


#include "acme/windowing/windowing.h"


namespace acme_windowing_jammy_x11
{

   class CLASS_DECL_ACME_WINDOWING_JAMMY_X11 windowing :
      virtual public ::acme::windowing::windowing
   {
   public:
      void initialize_windowing() override;
      bool init_threads() override { return true; }
      ::windowing::enum_windowing calculate_ewindowing() override;
      void main_send(const ::procedure & procedure) override;
      void main_post(const ::procedure & procedure) override;
      void user_send(const ::procedure & procedure) override;
      void user_post(const ::procedure & procedure) override;
      void windowing_application_on_system_start() override;
      void run() override;
   };

} // namespace acme_windowing_jammy_x11
