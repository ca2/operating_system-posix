#include "platform.h"
#include "window_base_impl.h"
#include "runtime_impl.h"


namespace acme_windowing_jammy_x11
{

   window_base::impl::~impl()
   {
      ready = false;
      if (!display || !xwindow) return;
      auto handle = xwindow;
      auto gc_handle = gc;
      xwindow = 0;
      gc = nullptr;
      auto s = display->state;
      display->send([s, handle, gc_handle] {
         s->destroy_native_window(handle, gc_handle);
      });
   }

} // namespace acme_windowing_jammy_x11
