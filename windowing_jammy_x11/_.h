#pragma once


#include "acme_windowing_jammy_x11/_.h"
#include "windowing_posix/_.h"


#if defined(_windowing_jammy_x11_project)
   #define CLASS_DECL_WINDOWING_JAMMY_X11  CLASS_DECL_EXPORT
#else
   #define CLASS_DECL_WINDOWING_JAMMY_X11  CLASS_DECL_IMPORT
#endif


class jammy_xkb_text_composition;


namespace windowing_jammy_x11
{

   class windowing;
   class display;
   class window;

} // namespace windowing_jammy_x11
