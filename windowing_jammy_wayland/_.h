#pragma once


#include "acme_windowing_jammy_wayland/_.h"
#include "windowing_posix/_.h"
//#include "windowing_system_wayland/_.h"
//#include "nano_user_wayland/_.h"


#if defined(_windowing_jammy_wayland_project)
   #define CLASS_DECL_WINDOWING_JAMMY_WAYLAND  CLASS_DECL_EXPORT
#else
   #define CLASS_DECL_WINDOWING_JAMMY_WAYLAND  CLASS_DECL_IMPORT
#endif



class jammy_xkb_text_composition;


namespace windowing_jammy_wayland
{


   class windowing;
   class display;
   class window;
   class x11data;


   using WINDOW = long;


} // namespace windowing_jammy_wayland


//#include "nano_user_wayland/_.h"



