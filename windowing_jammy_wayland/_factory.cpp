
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



// #include "text_composition_client.h"
// #include "graphics.h"
// #include "display.h"
// #include "window.h"
// #include "windowing.h"
// #include "text_composition_client.h"
// #include "icon.h"
// #include "cursor.h"
// #include "keyboard.h"
// #include "monitor.h"
//
//
// __FACTORY_EXPORT void nano_user_wayland_factory(::factory::factory * pfactory);
//
// __FACTORY_EXPORT void windowing_wayland_factory(::factory::factory * pfactory)
// {
//
//    nano_user_wayland_factory(pfactory);
//
//    printf("windowing_wayland factory\n");
//
//    pfactory->add_factory_item < ::windowing_wayland::buffer, ::graphics::graphics > ();
//
//    pfactory->add_factory_item < ::windowing_wayland::display, ::windowing::display > ();
//    pfactory->add_factory_item < ::windowing_wayland::window, ::windowing::window > ();
//    pfactory->add_factory_item < ::windowing_wayland::windowing, ::windowing::windowing > ();
//    pfactory->add_factory_item < ::windowing_wayland::text_composition_client, ::user::text_composition_client > ();
//
//    pfactory->add_factory_item < ::windowing_wayland::icon, ::windowing::icon > ();
//    pfactory->add_factory_item < ::windowing_wayland::cursor, ::windowing::cursor > ();
//    pfactory->add_factory_item < ::windowing_wayland::keyboard, ::windowing::keyboard > ();
//
//    pfactory->add_factory_item < ::windowing::monitor > ();
//
//
// }
//
//
//




IMPLEMENT_FACTORY(windowing_jammy_wayland)
{
    pfactory->add_factory_item<::windowing_jammy_wayland::display, ::acme::windowing::display>();
    pfactory->add_factory_item<::windowing_jammy_wayland::window, ::acme::windowing::window>();
    pfactory->add_factory_item<::windowing_jammy_wayland::windowing, ::acme::windowing::windowing>();
    pfactory->add_factory_item<::windowing_jammy_wayland::display, ::windowing::display>();
    pfactory->add_factory_item<::windowing_jammy_wayland::window, ::windowing::window>();
    pfactory->add_factory_item<::windowing_jammy_wayland::windowing, ::windowing::windowing>();
    pfactory->add_factory_item<::windowing_jammy_wayland::graphics, ::graphics::graphics>();
    pfactory->add_factory_item<::windowing_jammy_wayland::native_monitor, ::windowing::monitor>();
    pfactory->add_factory_item<::windowing::keyboard>();
    pfactory->add_factory_item<::windowing::icon>();
    pfactory->add_factory_item<::windowing::cursor>();
    pfactory->add_factory_item<::user::text_composition_client>();
    pfactory->add_factory_item<::windowing_jammy_wayland::copydesk, ::user::copydesk>();
    pfactory->add_factory_item<::node_jammy::notify_icon, ::user::notify_icon>();
}
