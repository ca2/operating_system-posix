#include "acme/_start.h"
#include "acme/_.h"
#ifndef CUBE
#include "jammy_notify_icon.h"
#endif

__FACTORY_IMPORT void node_linux_factory(::factory::factory * pfactory);

IMPLEMENT_FACTORY(node_jammy_wayland)
{
   node_linux_factory(pfactory);
#ifndef CUBE
   pfactory->add_factory_item<::node_jammy::notify_icon, ::user::notify_icon>();
#endif
}
