#pragma once


#include "aura/user/user/copydesk.h"


namespace acme_windowing_jammy_x11 { class runtime; }


namespace windowing_jammy_x11
{

   class copydesk : public ::user::copydesk
   {
   public:
      bool get_plain_text(::string & text, enum_flag flags = e_flag_none) override;
      bool has_plain_text() override;
      bool _set_plain_text(const ::scoped_string & text) override;
      bool _get_plain_text(::string & text) override;
      bool _has_plain_text() override;

      bool _has_filea() override;
      bool _get_filea(::file::path_array_base & paths, enum_op & operation) override;
      bool _set_filea(const ::file::path_array_base & paths, enum_op operation) override;
      bool _has_image() override;
      bool _desk_to_image(::image::image * image) override;
      bool _image_to_desk(const ::image::image *) override { return false; }

   private:
      ::acme_windowing_jammy_x11::runtime * clipboard_runtime() const;
      bool get_png_data_uri(::string & uri);
   };

} // namespace windowing_jammy_x11
