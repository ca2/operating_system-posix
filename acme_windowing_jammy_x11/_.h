#pragma once


#include "acme/_.h"


#if defined(_acme_windowing_jammy_x11_project)
#define CLASS_DECL_ACME_WINDOWING_JAMMY_X11  CLASS_DECL_EXPORT
#else
#define CLASS_DECL_ACME_WINDOWING_JAMMY_X11  CLASS_DECL_IMPORT
#endif


struct _XDisplay;


namespace acme_windowing_jammy_x11
{


   using x11_window_handle = unsigned long;

   class display;
   class window;
   class windowing;
   class runtime;
   class window_base;


} // namespace acme_windowing_jammy_x11
