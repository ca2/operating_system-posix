#include "acme/_start.h"
#include "acme/_.h"
#ifndef CUBE
#include "jammy_notify_icon.h"
#endif

#ifdef FREEBSD
__FACTORY_IMPORT void node_freebsd_factory(::factory::factory * pfactory);
#elif defined(OPENBSD)
__FACTORY_IMPORT void node_openbsd_factory(::factory::factory * pfactory);
#else
__FACTORY_IMPORT void node_linux_factory(::factory::factory * pfactory);
#endif

IMPLEMENT_FACTORY(node_jammy_x11)
{
#ifdef FREEBSD
   node_freebsd_factory(pfactory);
#elif defined(OPENBSD)
   node_openbsd_factory(pfactory);
#else
   node_linux_factory(pfactory);
#endif
#ifndef CUBE
   pfactory->add_factory_item<::node_jammy::notify_icon, ::user::notify_icon>();
#endif
}
