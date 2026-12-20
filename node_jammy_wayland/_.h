// Changed by camilo on 2021-12-09 13:40 BRT <3ThomasBorregaardSorensen!!
#pragma once


#include "windowing_wayland/_.h"


//#include <gtk/gtk.h>
//#include <gdk/gdk.h>


//#include "gdk_gdk.h"


#include "gtk4_gtk4.h"


#if defined(_node_wayland_project)
   #define CLASS_DECL_NODE_WAYLAND  CLASS_DECL_EXPORT
#else
   #define CLASS_DECL_NODE_WAYLAND  CLASS_DECL_IMPORT
#endif



namespace node_wayland
{


   class node;


} // namespace node_gtk4


//#define __matter(TYPE) ::place(___new< ::matter<TYPE> >())


//#include "gtk.h"

// inline void copy(::i32_rectangle * prectTarget, const GdkRectangle * prectSource)
// {
//
//    prectTarget->left = prectSource->x;
//    prectTarget->top = prectSource->y;
//    prectTarget->right = prectSource->x + prectSource->width;
//    prectTarget->bottom = prectSource->y + prectSource->height;
//
// }
//

