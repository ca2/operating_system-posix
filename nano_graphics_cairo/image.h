#pragma once

#include "acme/nano/graphics/image.h"
#include <cairo/cairo.h>

namespace cairo::nano::graphics
{
   class image : virtual public ::nano::graphics::image
   {
   public:
      cairo_surface_t * m_surface = nullptr;

      ~image() override;
      ::i32_size size() const override;
      void * get_buffer() override;
      void load_image_file(const void * data, memsize size) override;
   };
}
