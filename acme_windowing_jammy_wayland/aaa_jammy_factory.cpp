#include "platform.h"
#include "aaa_jammy_backend.h"



IMPLEMENT_FACTORY(acme_windowing_wayland)
{
   pfactory->add_factory_item<::acme_jammy_wayland::display, ::acme::windowing::display>();
   pfactory->add_factory_item<::acme_jammy_wayland::window, ::acme::windowing::window>();
   pfactory->add_factory_item<::acme_jammy_wayland::windowing, ::acme::windowing::windowing>();
}
