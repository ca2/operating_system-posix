#include "acme/_start.h"
#include "acme/_.h"

__FACTORY_IMPORT void node_linux_factory(::factory::factory * pfactory);

IMPLEMENT_FACTORY(node_jammy_wayland)
{
   node_linux_factory(pfactory);
}
