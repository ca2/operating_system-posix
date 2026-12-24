#include "platform.h"
#include "display.h"
#include "window.h"
#include "windowing.h"


IMPLEMENT_FACTORY(acme_windowing_jammy_x11)
{

   pfactory->add_factory_item<::acme_windowing_jammy_x11::display, ::acme::windowing::display>();
   pfactory->add_factory_item<::acme_windowing_jammy_x11::window, ::acme::windowing::window>();
   pfactory->add_factory_item<::acme_windowing_jammy_x11::windowing, ::acme::windowing::windowing>();

}
