#pragma once


#include "aura/graphics/graphics/double_buffer.h"
#include "aura/graphics/graphics/bitmap_source_buffer.h"


namespace windowing_jammy_x11
{

   class graphics :
      virtual public ::graphics::double_buffer_graphics,
      virtual public ::graphics::bitmap_source_buffer_graphics
   {
   public:
      void initialize_graphics_graphics(::windowing::window * pwindow) override;
      bool buffer_lock_round_swap_key_buffers() override;
      void on_update_screen(::graphics::buffer_item * item) override;
   };

} // namespace windowing_jammy_x11
