#include "platform.h"
#include "graphics.h"
#include "window.h"
#include "acme_windowing_jammy_wayland/window_base.h"
#include "acme/parallelization/synchronous_lock.h"
#include "acme/user/user/key.h"
#include "aura/platform/application.h"
#include "aura/platform/system.h"
#include "aura/platform/session.h"
#include "aura/user/user/interaction.h"
#include "aura/user/user/interaction_thread.h"
#include "aura/user/user/interaction_graphics_thread.h"
#include "aura/graphics/graphics/buffer_item.h"
#include "aura/graphics/image/image.h"
#include "aura/graphics/image/image_pixmap_lease.h"
#include "aura/message/user.h"
#include <linux/input-event-codes.h>
#include <xkbcommon/xkbcommon-keysyms.h>
#include <cstdlib>
#include "jammy_xkb_text_composition.h"

namespace windowing_jammy_wayland
{

   void graphics::initialize_graphics_graphics(::windowing::window * window)
   {
      ::graphics::double_buffer_graphics::initialize_graphics_graphics(window);
      ::graphics::bitmap_source_buffer_graphics::initialize_graphics_graphics(window);
   }
   bool graphics::buffer_lock_round_swap_key_buffers()
   {
      const bool swapped = ::graphics::double_buffer_graphics::buffer_lock_round_swap_key_buffers();
      return ::graphics::bitmap_source_buffer_graphics::buffer_lock_round_swap_key_buffers() && swapped;
   }
   void graphics::on_update_screen(::graphics::buffer_item * item)
   {
      ::cast<::windowing_jammy_wayland::window> window = m_pwindow;
      if (!window || !item || window->has_destroying_flag() || window->has_finishing_flag()) return;
      auto interaction = window->user_interaction();
      if (!interaction || interaction->has_destroying_flag() || interaction->has_finishing_flag()) return;
      auto pnative = window->m_pacmewindowingjammywaylandwindow;
      auto pimage = item->m_pimageBufferItem;
      if (!pnative || !pimage.ok()) return;
      if (!window->m_visible)
      {
         if (!interaction->const_layout().sketch().is_screen_visible()) return;
         window->show_window(::user_interface::e_show_window_show_normal);
      }
      auto image = pimage->map(::image::e_map_read_only);
      if (!image || !image->data()) return;
      pnative->present(image->data(), image->width(), image->height(), image->m_iScan);
   }
}
