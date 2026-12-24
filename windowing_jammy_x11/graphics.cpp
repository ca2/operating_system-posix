#include "platform.h"
#include "graphics.h"
#include "window.h"
#include "acme_windowing_jammy_x11/window_base.h"
#include "aura/user/user/interaction.h"
#include "aura/graphics/graphics/buffer_item.h"
#include "aura/graphics/image/image.h"
#include "aura/graphics/image/image_pixmap_lease.h"


namespace windowing_jammy_x11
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
      ::cast<::windowing_jammy_x11::window> window = m_pwindow;
      if (!window || !item || window->has_destroying_flag() || window->has_finishing_flag()) return;
      auto interaction = window->user_interaction();
      if (!interaction || interaction->has_destroying_flag() || interaction->has_finishing_flag()) return;
      auto pnative = window->m_pacmewindowingjammyx11window;
      auto pimage = item->m_pimageBufferItem;
      if (!pnative || !pimage.ok()) return;
      if (!window->m_visible)
      {
         if (!interaction->const_layout().sketch().is_screen_visible()) return;
         window->show_window(::user_interface::e_show_window_show_normal);
      }
      if (interaction->const_layout().design().display() != e_display_none)
      {
         window->configure_window_unlocked();
      }
      bool bChangedPosition = false;
      bool bChangedSize = false;
      window->strict_set_window_position_unlocked(bChangedPosition, bChangedSize);
      auto image = pimage->map(::image::e_map_read_only);
      if (!image || !image->data()) return;
      pnative->present(image->data(), image->width(), image->height(), image->m_iScan);
   }

} // namespace windowing_jammy_x11
