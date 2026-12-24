#include "platform.h"
#include "copydesk.h"
#include "graphics.h"
#include "display.h"
#include "window.h"
#include "windowing.h"
#include "monitor.h"
#include "aura/windowing/keyboard.h"
#include "aura/windowing/icon.h"
#include "aura/windowing/cursor.h"
#include "aura/user/user/text_composition_client.h"
#include "node_jammy_wayland/jammy_notify_icon.h"


IMPLEMENT_FACTORY(windowing_jammy_x11)
{
   pfactory->add_factory_item<::windowing_jammy_x11::display, ::acme::windowing::display>();
   pfactory->add_factory_item<::windowing_jammy_x11::window, ::acme::windowing::window>();
   pfactory->add_factory_item<::windowing_jammy_x11::windowing, ::acme::windowing::windowing>();
   pfactory->add_factory_item<::windowing_jammy_x11::display, ::windowing::display>();
   pfactory->add_factory_item<::windowing_jammy_x11::window, ::windowing::window>();
   pfactory->add_factory_item<::windowing_jammy_x11::windowing, ::windowing::windowing>();
   pfactory->add_factory_item<::windowing_jammy_x11::graphics, ::graphics::graphics>();
   pfactory->add_factory_item<::windowing_jammy_x11::native_monitor, ::windowing::monitor>();
   pfactory->add_factory_item<::windowing::keyboard>();
   pfactory->add_factory_item<::windowing::icon>();
   pfactory->add_factory_item<::windowing::cursor>();
   pfactory->add_factory_item<::user::text_composition_client>();
   pfactory->add_factory_item<::windowing_jammy_x11::copydesk, ::user::copydesk>();
   pfactory->add_factory_item<::node_jammy::notify_icon, ::user::notify_icon>();
}
