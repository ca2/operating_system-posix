#include "acme/_start.h"
#include "acme/_.h"
#include "acme/accessibility/accessibility.h"
#include "acme/accessibility/main_window.h"
#include "acme/parallelization/critical_section.h"
#include "accessibility_atspi/automation.h"
#include "accessibility_posix/_.h"
#include "accessibility_posix/application.h"

namespace accessibility_wayland
{
   class accessibility : public ::accessibility::accessibility
   {
   public:
      ::accessibility::automation::element_pointer automation_desktop() override
      {
         return ::accessibility_atspi::desktop();
      }

      ::pointer<::accessibility::automation::menu_selection_result> select_application_menu(
         const ::accessibility::automation::menu_selection_request & request) override
      {
         static ::critical_section transactions;
         ::critical_section_lock lock(&transactions);
         return ::accessibility::accessibility::select_application_menu(request);
      }
   };
}

IMPLEMENT_FACTORY(accessibility_jammy_wayland)
{
   pfactory->add_factory_item<::accessibility_wayland::accessibility, ::accessibility::accessibility>();
   pfactory->add_factory_item<::accessibility_posix::application, ::accessibility::application>();
   pfactory->add_factory_item<::accessibility::main_window>();
}
