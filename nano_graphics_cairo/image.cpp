#include "platform.h"
#include "image.h"
#include "acme/prototype/geometry2d/size.h"
#include <cstring>

namespace cairo::nano::graphics
{
   image::~image()
   {
      if (m_surface) cairo_surface_destroy(m_surface);
   }

   ::i32_size image::size() const
   {
      if (!m_surface) return {};
      return {cairo_image_surface_get_width(m_surface), cairo_image_surface_get_height(m_surface)};
   }

   void * image::get_buffer()
   {
      if (!m_surface) return nullptr;
      cairo_surface_flush(m_surface);
      return cairo_image_surface_get_data(m_surface);
   }

   void image::load_image_file(const void * data, memsize size)
   {
      struct png_input
      {
         const unsigned char * next;
         memsize remaining;
      } input{static_cast<const unsigned char *>(data), size};

      auto read = [](void * closure, unsigned char * target, unsigned int length) -> cairo_status_t
      {
         auto & stream = *static_cast<png_input *>(closure);
         if (length > stream.remaining) return CAIRO_STATUS_READ_ERROR;
         std::memcpy(target, stream.next, length);
         stream.next += length;
         stream.remaining -= length;
         return CAIRO_STATUS_SUCCESS;
      };

      auto surface = cairo_image_surface_create_from_png_stream(read, &input);
      if (cairo_surface_status(surface) != CAIRO_STATUS_SUCCESS)
      {
         cairo_surface_destroy(surface);
         throw ::exception(error_failed, "Could not decode the PNG image");
      }
      if (m_surface) cairo_surface_destroy(m_surface);
      m_surface = surface;
   }
}
