#include "platform.h"
#include "display.h"
#include "window.h"
#include "windowing.h"


IMPLEMENT_FACTORY(acme_windowing_jammy_wayland)
{

    pfactory->add_factory_item<::acme_windowing_jammy_wayland::display, ::acme::windowing::display>();
    pfactory->add_factory_item<::acme_windowing_jammy_wayland::window, ::acme::windowing::window>();
    pfactory->add_factory_item<::acme_windowing_jammy_wayland::windowing, ::acme::windowing::windowing>();


}




