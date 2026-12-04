//
// Created by camilo on 10/6/23 <3ThomasBorregaardSorensen!!
//
// Created by camilo on 2024-09-16 10:22 <3ThomasBorregaardSorensen!!
// Merged gtk4_widget.cpp...
//
// window(1) Created by camilo on 31/01/2022 15:37 <3ThomasBorregaardSorensen!!
// Modified 2023-10-05 23:50
// Merged window(1) by camilo on 2024-09-26 18:23 <3ThomasBorregaardSorensen!!
//
#include "platform.h"
#include "aura/graphics/graphics/frame_trace.h"
#include "display.h"
#include "window.h"
#include "windowing.h"
//#include "SubclassedGizmo.h"
#include <acme/platform/scoped_restore.h>

#include "SubclassedModelButton.h"
#include "acme/constant/user_message.h"
#include "acme/constant/windowing2.h"
#include "acme/graphics/image/pixmap.h"
#include "acme/integrate/cairo.h"
#include "acme/nano/graphics/context.h"
#include "acme/operating_system/a_system_menu.h"
#include "acme/platform/application.h"
#include "acme/platform/system.h"
#include "acme/user/user/interaction.h"
#include "acme/user/user/mouse.h"
#include "acme/user/micro/elemental.h"
#include "acme/user/micro/dialog.h"
#include "acme/user/micro/main_window.h"
#include "acme/prototype/geometry2d/_text_stream.h"
#include "acme/constant/_user_key_text.h"
#include "acme/nano/nano.h"
#include "acme/nano/graphics/brush.h"
#include "acme/nano/graphics/pen.h"
//#include "acme/user/micro/interchange.h"

#ifdef GDK_WINDOWING_X11
#include <gdk/x11/gdkx.h>
#include <X11/Xlib.h>
#endif


#ifdef DEBIAN_LINUX

void             gtk_css_provider_load_from_string (GtkCssProvider  *css_provider,
                                                  const char      *psz)
{

   gtk_css_provider_load_from_data(css_provider, psz, string_safe_length(psz));

                  }

#endif


namespace gtk4
{


   namespace acme
   {


      namespace windowing
      {

static void
on_drawing_area_resize(
   GtkDrawingArea * pdrawingarea,
   int width,
   int height,
   gpointer pdata) noexcept
{

   auto pwindow =
      static_cast<::gtk4::acme::windowing::window *>(pdata);

   try
   {

      pwindow->_on_drawing_area_resize(width, height);

   }
   catch (const ::exception & exception)
   {

      information()
         << "Exception in GtkDrawingArea::resize: "
         << exception.get_message();

   }
   catch (...)
   {

      information()
         << "Unknown exception in GtkDrawingArea::resize";

   }

}
static void on_im_update(
   GtkEventControllerKey* controller,
   gpointer user_data)
{
   auto pwindow =
      static_cast<::gtk4::acme::windowing::window*>(user_data);

   // This signal means the IM context consumed a keypress.
   // It does not provide committed text.
}
         static void on_window_is_active_changed(GObject *window, GParamSpec *pspec, gpointer p) {
            auto pwindow = (::gtk4::acme::windowing::window*)p;
            gboolean is_active = gtk_window_is_active(GTK_WINDOW(window));

            pwindow->_on_window_is_active_change(is_active);
#if AURA_FRAME_TRACE_LEVEL >= 3
            if (is_active) {
               g_print("Main window is active\n");
            } else {
               g_print("Main window is inactive\n");
            }
#endif
         }

         static void on_focus_changed(GObject *widget, GParamSpec *pspec, gpointer p) {
            auto pwindow = (::gtk4::acme::windowing::window*)p;
            gboolean has_keyboard_focus = gtk_widget_has_focus(GTK_WIDGET(widget));
#if AURA_FRAME_TRACE_LEVEL >= 3
            if (has_keyboard_focus) {
               g_print("Widget gained focus\n");
            } else {
               g_print("Widget lost focus\n");
            }
#endif

            pwindow->_on_focus_changed(has_keyboard_focus);
         }


         static void
         GtkDrawingAreaDrawFunc(
         GtkDrawingArea* drawing_area,
          cairo_t* cr, int width, int height, gpointer p)
         {

            auto pwindow = (::gtk4::acme::windowing::window*)p;

#if AURA_FRAME_TRACE_LEVEL >= 3
            informationf(
               "GtkDrawingAreaDrawFunc width, height %d, %d",
               width,
               height);
#endif
            pwindow->_on_cairo_draw(GTK_WIDGET(drawing_area), cr, {width, height});

         }


         static void on_button_pressed(GtkGestureClick* pgesture, int n_press, double x, double y, gpointer p)
         {

            auto pwindow = (::gtk4::acme::windowing::window*)p;

            pwindow->_on_button_pressed(pgesture, n_press, x, y);

         }


         static void on_button_released(GtkGestureClick* pgesture, int n_press, double x, double y, gpointer p)
         {

            information("::gtk4::acme::windowing::on_button_released");

            auto pwindow = (::gtk4::acme::windowing::window*)p;

            pwindow->_on_button_released(pgesture, n_press, x, y);

         }


         static void on_button_stopped(GtkGestureClick* pgesture, gpointer p)
         {

            auto pwindow = (::gtk4::acme::windowing::window*)p;


  informationf(
      "GtkGestureClick click series stopped: gesture=%p",
      pgesture);
            pwindow->_on_button_stopped(pgesture);

         }


         static void on_motion_notify(GtkEventControllerMotion* pcontroller, double x, double y, gpointer p)
         {

            auto pwindow = (::gtk4::acme::windowing::window*)p;

            pwindow->_on_motion_notify(pcontroller, x, y);

         }


         static void on_enter_notify(GtkEventControllerMotion* pcontroller, double x, double y, gpointer p)
         {

            auto pwindow = (::gtk4::acme::windowing::window*)p;

            pwindow->_on_enter_notify(pcontroller, x, y);

         }


         static void on_window_visibility_changed(GObject* object, GParamSpec* pspec, gpointer p)
         {

            auto pwindow = (::gtk4::acme::windowing::window*)p;

            pwindow->_on_window_visibility_changed(object, pspec);

         }


         static gboolean on_window_close_request(GtkWindow* pgtkwindow, gpointer p)
         {

            auto pwindow = (::gtk4::acme::windowing::window*)p;

            return pwindow->_on_window_close_request(pgtkwindow);

         }


         void on_window_sizing(GObject* pgobject, GParamSpec* pspec, gpointer p)
         {

            if (g_strcmp0(pspec->name, "default-width") == 0
               || g_strcmp0(pspec->name, "default-height") == 0)
            {

               auto pwindow = (::gtk4::acme::windowing::window*)p;

               if (GTK_IS_WINDOW(pgobject))
               {

                  auto pgtkwindow = GTK_WINDOW(pgobject);

                  int iWidth;
                  int iHeight;

                  if (gtk_window_is_maximized(pgtkwindow))
                  {

                     iWidth = pwindow->m_sizeOnSizeZoomed.cx;

                     iHeight = pwindow->m_sizeOnSizeZoomed.cy;

                  }
                  else
                  {

                     iWidth = pwindow->m_sizeOnSizeRestored.cx;

                     iHeight = pwindow->m_sizeOnSizeRestored.cy;

                  }

                  gtk_window_get_default_size(pgtkwindow, &iWidth, &iHeight);

                  pwindow->_on_size(iWidth, iHeight);

               }

            }

         }


         static void on_size_allocate(GtkWidget* widget, GdkRectangle* allocation, gpointer p)
         {

            auto pwindow = (::gtk4::acme::windowing::window*)p;

            pwindow->_on_size_allocate(widget, allocation);

         }


         void on_window_realize(GtkWidget* self, gpointer p)
         {

            auto pwindow = (::gtk4::acme::windowing::window*)p;

            pwindow->_on_window_realize();

         }


         static void on_geometry_changed(GdkToplevel* toplevel, GParamSpec* pspec, gpointer p)
         {

            auto pwindow = (::gtk4::acme::windowing::window*)p;

            pwindow->_on_geometry_change();

         }


         static void on_maximize_notify(GObject* object, GParamSpec* pspec, gpointer p)
         {

            auto pwindow = (::gtk4::acme::windowing::window*)p;

            if (GTK_IS_WINDOW(object))
            {

               GtkWindow* window = GTK_WINDOW(object);

               gboolean is_maximized = gtk_window_is_maximized(window);

               if (is_maximized)
               {

                  pwindow->_on_display_change(e_display_zoomed);

               }
               else
               {

                  pwindow->_on_display_change(e_display_normal);

               }

            }

         }


         static void on_window_state(GdkToplevel* toplevel, GdkToplevelState state, gpointer p)
         {

            auto pwindow = (::gtk4::acme::windowing::window*)p;

            if (state & GDK_TOPLEVEL_STATE_MINIMIZED)
            {

               pwindow->_on_display_change(e_display_iconic);

            }
            else if (state & GDK_TOPLEVEL_STATE_FULLSCREEN)
            {

               pwindow->_on_display_change(e_display_full_screen);

            }

         }


         static void on_toplevel_compute_size(GdkToplevel* self, GdkToplevelSize* size, gpointer p)
         {

            auto pwindow = (::gtk4::acme::windowing::window*)p;

            pwindow->_on_toplevel_compute_size(self, size);

         }


         static void on_window_button_pressed(GtkGestureClick* gesture, int n_press, double x, double y, gpointer p)
         {

            auto pitem = (::operating_system::a_system_menu_item*)p;

            auto pwindow = (::gtk4::acme::windowing::window*)pitem->m_pWindowingImplWindow;

            pwindow->_on_window_button_pressed(pitem, gesture, n_press, x, y);

         }


         static void on_window_button_released(GtkGestureClick* gesture, int n_press, double x, double y, gpointer p)
         {

            auto pitem = (::operating_system::a_system_menu_item*)p;

            auto pwindow = (::gtk4::acme::windowing::window*)pitem->m_pWindowingImplWindow;

            pwindow->_on_window_button_released(pitem, gesture, n_press, x, y);

         }


         static void on_window_simple_action(GSimpleAction* action, GVariant* parameter, gpointer p)
         {

            auto pwindow = (::gtk4::acme::windowing::window*)p;

            gchar* name = nullptr;

            g_object_get(action, "name", &name, nullptr);

            pwindow->_on_window_simple_action(name, nullptr);

            g_free(name);

         }


         /* Callback function to handle key press happenings */
         static gboolean on_key_pressed(GtkEventControllerKey* controller, guint keyval, guint keycode,
                                        GdkModifierType state, gpointer user_data)
         {

            auto pwindow = (window*)user_data;
            /* Print the key that was pressed */
            //      g_print("Key pressed: %s\n", gdk_keyval_name(keyval));

            ::string str = gdk_keyval_name(keyval);

            if (pwindow->_on_gtk_key_pressed(controller, keyval, keycode, state))
            {

               return true;

            }

            /* Return FALSE to propagate the happening further */
            return FALSE;

         }


         /* Callback function to handle key press happenings */
         static void on_key_released(GtkEventControllerKey* controller, guint keyval, guint keycode,
                                         GdkModifierType state, gpointer user_data)
         {

            auto pwindow = (window*)user_data;
            /* Print the key that was pressed */
            //      g_print("Key pressed: %s\n", gdk_keyval_name(keyval));

            ::string str = gdk_keyval_name(keyval);

            pwindow->_on_gtk_key_released(controller, keyval, keycode, state);
//            {
///
   ///            return true;
///
   //         }

            /* Return FALSE to propagate the happening further */
            //return FALSE;

         }


         /* Callback function to handle text composition (composed input) */
         static gboolean on_text_input(GtkEventControllerKey* controller, const gchar* text, gpointer user_data)
         {
            /* Print the composed text (typed string) */
            //            g_print("Composed text: %s\n", text);

            auto pwindow = (window*)user_data;
            /* Print the key that was pressed */
            //      g_print("Key pressed: %s\n", gdk_keyval_name(keyval));

            //::string str=gdk_keyval_name(keyval);

            //pwindow->_on_text(text);


            /* Return FALSE to allow further happening processing */
            return FALSE;

         }


         // Callback for the scroll event
         static gboolean on_scroll(GtkEventControllerScroll *controller, gdouble dx, gdouble dy, gpointer user_data)
         {

            // dx and dy are the scroll deltas

            g_print("Scroll event: dx=%.2f, dy=%.2f\n", dx, dy);

            auto pwindow = (window*)user_data;

            /* Print the key that was pressed */
            //      g_print("Key pressed: %s\n", gdk_keyval_name(keyval));

            //::string str = gdk_keyval_name(keyval);

            if (pwindow->_on_gtk_scroll(controller, dx, dy))
            {

               return true;

            }

            // Return TRUE if the event is handled
            return TRUE;

         }


         window::window()
         {


            m_bHasFocusCached = false;

            m_bIsActiveCached = false;

            m_bInhibitQueueDraw = false;

            m_bHasKeyboardFocus = false;

            m_pgtkwidget = nullptr;
            m_pdrawingarea = nullptr;

            m_pgtkeventcontrollerKey = nullptr;

            m_pgtkeventcontrollerScroll = nullptr;

         }


         window::~window()
         {

            m_pnanographicscontext.release();

         }


         ::gtk4::acme::windowing::windowing* window::gtk4_acme_windowing()
         {

            auto pwindowingsystem = system()->acme_windowing();

            return dynamic_cast<::gtk4::acme::windowing::windowing*>(pwindowingsystem);

         }


         void on_window_map(GtkWidget* widget, gpointer p)
         {

            auto pwindowbase = (window*)p;

            pwindowbase->_on_window_map();

         }


         void window::_on_size_allocate(GtkWidget* pwidget, GdkRectangle* prectangle)
         {

            ::pointer<::acme::user::interaction> pacmeuserinteraction = m_pacmeuserinteraction;

            if (pacmeuserinteraction)
            {

               pacmeuserinteraction->set_rectangle(this->get_window_rectangle());

            }

         }


        void window::_defer_get_window_rectangle_unlocked()
        {

           if (system()->acme_windowing()->get_ewindowing()
              == ::windowing::e_windowing_wayland)
           {

              return;

           }

           auto rectangleWindow = get_window_rectangle_unlocked();

           const auto sizeWindow = rectangleWindow.size();

           // Do not destroy the valid cached size during initial mapping.
           if (sizeWindow.cx <= 1 || sizeWindow.cy <= 1)
           {

              informationf(
                 "Ignoring invalid temporary GTK window size %d, %d",
                 sizeWindow.cx,
                 sizeWindow.cy);

              return;

           }

           ::pointer<::acme::user::interaction> pinteraction =
              m_pacmeuserinteraction;

           if (pinteraction)
           {

              pinteraction->set_rectangle(rectangleWindow);

           }

           m_pointWindow = rectangleWindow.top_left();
           m_sizeWindow = sizeWindow;

           informationf(
              "Updated m_sizeWindow to %d, %d",
              m_sizeWindow.cx,
              m_sizeWindow.cy);

        }


         bool window::_on_gtk_key_pressed(GtkEventControllerKey* controller, guint keyval, guint keycode,
                                          GdkModifierType state)
         {

            _on_gtk_key_pressed(keyval, keycode);

            return false;

         }


         bool window::_on_gtk_key_released(GtkEventControllerKey* controller, guint keyval, guint keycode,
                                           GdkModifierType state)
         {

            _on_gtk_key_released(keyval, keycode);

            return false;

         }


         void window::_on_gtk_key_pressed(::u64 uGtkKey, ::u64 uGtkKeyCode)
         {

         }


         void window::_on_gtk_key_released(::u64 uGtkKey, ::u64 uGtkKeyCode)
         {
         }


         bool window::_on_gtk_scroll(GtkEventControllerScroll * peventcontrollerScroll, double dx, double dy)
         {

            return false;

         }


         void window::_on_text(const scoped_string& scopedstr)
         {

         }


         void window::_on_window_map()
         {

            if (GTK_IS_WINDOW(m_pgtkwidget))
            {

               GtkNative* pgtknative = gtk_widget_get_native(m_pgtkwidget);

               GdkSurface* surface = gtk_native_get_surface(pgtknative);

               GdkToplevel* toplevel = GDK_TOPLEVEL(surface);

               g_signal_handlers_disconnect_by_func(
                  toplevel,
                  reinterpret_cast<gpointer>(on_toplevel_compute_size),
                  this);

               g_signal_connect(toplevel, "compute-size", G_CALLBACK(on_toplevel_compute_size), this);

               //if (system()->acme_windowing()->get_ewindowing() == ::windowing::e_windowing_wayland)
               //{

                 // g_signal_connect(toplevel, "state", G_CALLBACK(on_window_state), this);

               //}
               //else
               {

                  _defer_get_window_rectangle_unlocked();

               }

            }
            else
            {

               _defer_get_window_rectangle_unlocked();

            }

         }


         void window::_on_window_realize()
         {

            if (GTK_IS_WINDOW(m_pgtkwidget))
            {

//               auto pnative = GTK_NATIVE(m_pgtkwidget);

//               auto psurface = GDK_SURFACE(gtk_native_get_surface(pnative));

//               auto ptoplevel = GDK_TOPLEVEL(psurface);

//               if (ptoplevel)
               {

                  //::string strStartupId;

                  //strStartupId = system()->get_application_server_name();

                  //information() << "set_startup_id: " << strStartupId;

                  //gdk_toplevel_set_startup_id(ptoplevel, strStartupId);

               }

            }

         }


         void window::_create_window()
         {

            information() << "gtk4::acme::windowing::window::_create_window()";

            m_pacmeuserinteraction->on_before_create_window(this);

            auto rectangleInitial = m_pacmeuserinteraction->initial_frame_rectangle();

            if(rectangleInitial.is_set())
            {

                m_pointWindow = rectangleInitial.top_left();

                m_sizeWindow = rectangleInitial.size();

            }

            bool bOk = false;

            auto pgtk4windowingsystem = gtk4_acme_windowing();

            int x = m_pointWindow.x;

            int y = m_pointWindow.y;

            int cx = m_sizeWindow.cx;

            int cy = m_sizeWindow.cy;

            if (cx <= 0)
            {

               cx = 300;

            }

            if (cy <= 0)
            {

               cy = 300;

            }

            informationf("m_pointWindow %d, %d", m_pointWindow.x, m_pointWindow.y);

            informationf("m_sizeWindow %d, %d", m_sizeWindow.cx, m_sizeWindow.cy);

            //auto pwindowOwner = owner_window();

            information() << "Checking if has owner window...";

            //if (pacmeuserinteractionOwner)
            {

               ::cast<::gtk4::acme::windowing::window> pwindowOwner = owner_window();

               // Dialogs need a real transient toplevel; menus use popovers.
               if (pwindowOwner && !dynamic_cast<::micro::dialog *>(m_pacmeuserinteraction.m_p))
               {

                  information() << "It has owner window...";

                  m_pgtkwidget = gtk_popover_new();

                  g_object_ref_sink(m_pgtkwidget);

                  gtk_popover_set_has_arrow(GTK_POPOVER(m_pgtkwidget), false);

                  gtk_popover_set_autohide(GTK_POPOVER(m_pgtkwidget), false);

                  auto rectanglePointingTo = m_rectanglePointingTo;

                  information() << "rectanglePointingTo: " << rectanglePointingTo;

                  // auto rectangleParent = pacmeuserinteractionOwner->get_rectangle();
                  //
                  // if (gtk4_display()->is_x11())
                  // {
                  //
                  //    rectangle1 -= rectangleParent.top_left();
                  //
                  //    information() << "rectangle1: " << rectangle1;
                  //
                  // }

                  GdkRectangle gdkrectanglePointingTo;

                  copy(gdkrectanglePointingTo, rectanglePointingTo);

                  gtk_popover_set_pointing_to(GTK_POPOVER(m_pgtkwidget), &gdkrectanglePointingTo);

                  gtk_widget_set_parent(m_pgtkwidget, pwindowOwner->m_pgtkwidget);

                  auto css_provider = gtk_css_provider_new();

                  ::string strCss;

                  // rbga, `a` set to 0.0 makes the window background transparent
                  strCss=".raw_and_transparent {border-radius:0px; box-shadow:none;border:0px;padding:0px;margin:0px;background-color: rgba(0, 0, 0, 0.0); }";

                  #if GTK_CHECK_VERSION(4, 12, 0)

                  gtk_css_provider_load_from_string(css_provider,
                     strCss);

                  #else

                  gtk_css_provider_load_from_data(css_provider,
                     strCss.c_str(), strCss.size());

#endif

                  gtk_style_context_add_provider_for_display(
                     gtk_widget_get_display(m_pgtkwidget),
                     (GtkStyleProvider*)css_provider, GTK_STYLE_PROVIDER_PRIORITY_USER);

                  gtk_widget_add_css_class(m_pgtkwidget, "transparent_no_margin");

               }

            }

            if (!m_pgtkwidget)
            {

               information() << "Going to call gtk_application_window_new";

               m_pgtkwidget = gtk_application_window_new(pgtk4windowingsystem->m_pgtkapplication);
               
               ::string strId = application()->m_strAppId;

               informationf("acme_windowing_gtk4 gtk_application_window_new");

               strId.find_replace("/", ".");

               strId.find_replace("_", "-");

               //gtk_window_set_startup_id(GTK_WINDOW(m_pgtkwidget), strId);

               gtk_window_set_decorated(GTK_WINDOW(m_pgtkwidget), false);

               if (dynamic_cast<::micro::dialog *>(m_pacmeuserinteraction.m_p))
               {
                  ::cast<window> pwindowOwner = owner_window();
                  if (pwindowOwner && GTK_IS_WINDOW(pwindowOwner->m_pgtkwidget))
                  {
                     gtk_window_set_transient_for(GTK_WINDOW(m_pgtkwidget), GTK_WINDOW(pwindowOwner->m_pgtkwidget));
                     gtk_window_set_modal(GTK_WINDOW(m_pgtkwidget), true);
                     information() << "Created transient modal micro dialog";
                  }
               }

               auto css_provider = gtk_css_provider_new();

               ::string strCss = ".window { background-color: rgba(0, 0, 0, 0.0); }";

#if GTK_CHECK_VERSION(4, 12, 0)

               gtk_css_provider_load_from_string(css_provider,
                  strCss);

#else

               gtk_css_provider_load_from_data(css_provider,
                  strCss.c_str(), strCss.size());

#endif

               gtk_style_context_add_provider_for_display(
                  gtk_widget_get_display(m_pgtkwidget),
                  (GtkStyleProvider*)css_provider, GTK_STYLE_PROVIDER_PRIORITY_USER);

               gtk_widget_add_css_class(m_pgtkwidget, "window");

            }

            bOk = m_pgtkwidget != nullptr;

            if (bOk)
            {

               _gtk_create_window_suffix(x, y, cx, cy);

               on_send_window_create_message();

            }

         }


         void window::on_send_window_create_message()
         {

            information() << "Going to message_call ::user::e_message_create";

            m_pacmeuserinteraction->message_call(::user::e_message_create);

         }


         void window::_gtk_create_window_suffix(::i32 x, ::i32 y, ::i32 cx, ::i32 cy)
         {

            informationf("cx, cy %d, %d", cx, cy);

            m_sizeOnSizeRestored.cx = cx;

            m_sizeOnSizeRestored.cy = cy;

            // Maximized size is set here just because it isn't know

            m_sizeOnSizeZoomed.cx = cx;

            m_sizeOnSizeZoomed.cy = cy;

            if (GTK_IS_WINDOW(m_pgtkwidget))
            {

               constexpr int minimum_width  = 100;
               constexpr int minimum_height = 100;

               gtk_widget_set_size_request(
                  m_pgtkwidget,
                  minimum_width,
                  minimum_height);

               int expected_width  = cx;
               int expected_height = cy;

               gtk_window_set_default_size(
                  GTK_WINDOW(m_pgtkwidget),
                  expected_width,
                  expected_height);

            }
            else
            {

               gtk_widget_set_size_request(m_pgtkwidget, cx, cy);

            }

            set_interface_client_size(m_sizeOnSizeRestored);

            m_pdrawingarea = gtk_drawing_area_new();

            g_signal_connect(
               m_pdrawingarea,
               "resize",
               G_CALLBACK(on_drawing_area_resize),
               this);

            gtk_drawing_area_set_content_width (GTK_DRAWING_AREA (m_pdrawingarea), cx);

            gtk_drawing_area_set_content_height (GTK_DRAWING_AREA (m_pdrawingarea), cy);

            gtk_widget_set_hexpand(m_pdrawingarea, true);

            gtk_widget_set_vexpand(m_pdrawingarea, true);

            gtk_drawing_area_set_draw_func(
               GTK_DRAWING_AREA(m_pdrawingarea),
               GtkDrawingAreaDrawFunc,
               this,
               nullptr
            );

            if (GTK_IS_POPOVER(m_pgtkwidget))
            {

               gtk_popover_set_child(GTK_POPOVER(m_pgtkwidget), m_pdrawingarea);

               // gtk_drawing_area_set_draw_func (GTK_DRAWING_AREA (area),
               //                                 draw_function,
               //                                 NULL, NULL);

               gtk_widget_add_css_class(m_pdrawingarea, "raw_and_transparent");

               auto pparent = gtk_widget_get_parent(m_pdrawingarea);

               gtk_widget_add_css_class(pparent, "raw_and_transparent");

            }
            else
            {

               gtk_window_set_child(GTK_WINDOW(m_pgtkwidget), m_pdrawingarea);

               // gtk_drawing_area_set_draw_func (GTK_DRAWING_AREA (area),
               //                                 draw_function,
               //                                 NULL, NULL);

            }

            m_pgtkgestureClick = gtk_gesture_click_new();

            gtk_gesture_single_set_button(GTK_GESTURE_SINGLE(m_pgtkgestureClick), 0);

            g_signal_connect(m_pgtkgestureClick, "pressed", G_CALLBACK(on_button_pressed), this);

            g_signal_connect(m_pgtkgestureClick, "released", G_CALLBACK(on_button_released), this);

            g_signal_connect(m_pgtkgestureClick, "stopped", G_CALLBACK(on_button_stopped), this);

            gtk_widget_add_controller(m_pdrawingarea, GTK_EVENT_CONTROLLER(m_pgtkgestureClick));

            m_pgtkeventcontrollerMotion = gtk_event_controller_motion_new();

            g_signal_connect(m_pgtkeventcontrollerMotion, "motion", G_CALLBACK(on_motion_notify), this);

            g_signal_connect(m_pgtkeventcontrollerMotion, "enter", G_CALLBACK(on_enter_notify), this);
            g_signal_connect(m_pgtkeventcontrollerMotion, "leave", G_CALLBACK(+[](
               GtkEventControllerMotion *, gpointer data)
            {
               auto pwindow = static_cast<window *>(data);
               auto phover = pwindow->m_pacmeuserinteractionHover;
               pwindow->m_pacmeuserinteractionHover.release();
               if (phover) phover->on_mouse_leave();
            }), this);

            gtk_widget_add_controller(m_pdrawingarea, m_pgtkeventcontrollerMotion);

            /* Create a key happening controller */
            m_pgtkeventcontrollerKey = gtk_event_controller_key_new();

            /* Connect the key press signal to the callback function */
            g_signal_connect(m_pgtkeventcontrollerKey, "key-pressed", G_CALLBACK(on_key_pressed), this);

            g_signal_connect(m_pgtkeventcontrollerKey, "key-released", G_CALLBACK(on_key_released), this);

         //   /* Connect the "im-update" signal to capture composed text */
           // g_signal_connect(m_pgtkeventcontrollerKey, "im-update", G_CALLBACK(on_text_input), this);

g_signal_connect(
   m_pgtkeventcontrollerKey,
   "im-update",
   G_CALLBACK(on_im_update),
   this);

            /* Add the key controller to the window */
            gtk_widget_add_controller(m_pdrawingarea, m_pgtkeventcontrollerKey);


            g_signal_connect(m_pdrawingarea, "notify::has-focus", G_CALLBACK(on_focus_changed), this);
            g_signal_connect(GTK_WINDOW(m_pgtkwidget), "notify::is-active", G_CALLBACK(on_window_is_active_changed), this);

            _enable_mouse_wheel_messages();


            {

               bool bFocusable = gtk_widget_get_focusable(m_pdrawingarea);
               bool bSensitive = gtk_widget_get_sensitive(m_pdrawingarea);
               bool bCanFocus = gtk_widget_get_can_focus(m_pdrawingarea);

               if (!bFocusable)
               {

                  gtk_widget_set_focusable(m_pdrawingarea, true);

               }

               if (!bSensitive)
               {

                  gtk_widget_set_sensitive(m_pdrawingarea, true);

               }

               if (!bCanFocus)
               {

                  gtk_widget_set_can_focus(m_pdrawingarea, true);

               }

               bool bFocusable2 = gtk_widget_get_focusable(m_pdrawingarea);
               bool bSensitive2 = gtk_widget_get_sensitive(m_pdrawingarea);
               bool bCanFocus2 = gtk_widget_get_can_focus(m_pdrawingarea);


               information() << "drawing_area focusable " << bFocusable;
               information() << "drawing_area sensitive " << bSensitive;
               information() << "drawing_area can_focus " << bCanFocus;

               information() << "drawing_area focusable2 " << bFocusable2;
               information() << "drawing_area sensitive2 " << bSensitive2;
               information() << "drawing_area can_focus2 " << bCanFocus2;

               information() << "drawing_area focusable2 " << bFocusable2;
               information() << "drawing_area sensitive2 " << bSensitive2;
               information() << "drawing_area can_focus2 " << bCanFocus2;

            }

            // Set the happening mask to enable button press and release happenings
            // gtk_widget_add_events(drawing_area, GDK_BUTTON_PRESS_MASK | GDK_BUTTON_RELEASE_MASK);
            //
            // // Connect signals for mouse button press and release happenings
            // g_signal_connect(drawing_area, "button-press-happening", G_CALLBACK(on_button_press_event), NULL);
            // g_signal_connect(drawing_area, "button-release-happening", G_CALLBACK(on_button_release_event), NULL);


            // Associate the gesture with the drawing area
            //gtk_widget_add_controller(m_pdrawingarea, GTK_EVENT_CONTROLLER(m_pgtkgestureClick));
            // Connect the draw happening to the callback function
            //        g_signal_connect(G_OBJECT(m_pdrawingarea), "draw", G_CALLBACK(on_draw_event), this);


            // Connect the size-allocate signal to handle window resize happenings
            //g_signal_connect(m_pgtkwidget, "size-allocate", G_CALLBACK(on_size_allocate), this);

            //g_signal_connect(GTK_WINDOW(m_pgtkwidget), "configure-happening", G_CALLBACK(on_window_configure_event), NULL);

            //g_signal_connect(GTK_WINDOW(m_pgtkwidget), "property-notify-happening", G_CALLBACK(on_window_property_notify), this);

            if (GTK_IS_WINDOW(m_pgtkwidget))
            {

               information() << "Going to connect notify::default-width";
               g_signal_connect(GTK_WINDOW(m_pgtkwidget), "notify::default-width", G_CALLBACK(on_window_sizing), this);
               information() << "Going to connect notify::default-height";
               g_signal_connect(GTK_WINDOW(m_pgtkwidget), "notify::default-height", G_CALLBACK(on_window_sizing), this);
               information() << "Going to connect close-request";
               g_signal_connect(GTK_WINDOW(m_pgtkwidget), "close-request", G_CALLBACK(on_window_close_request), this);

            }

            // Handle the custom resizing
            //ResizeData resize_data = {FALSE, RESIZE_NONE, 0, 0, 0, 0};

            // Connect happening handlers for resizing
            //g_signal_connect(G_OBJECT(m_pgtkwidget), "button-press-happening", G_CALLBACK(on_button_press_event), this);
            //g_signal_connect(G_OBJECT(m_pgtkwidget), "button-release-happening", G_CALLBACK(on_button_release_event), this);
            //g_signal_connect(G_OBJECT(m_pgtkwidget), "motion-notify-happening", G_CALLBACK(on_motion_notify_event), this);
            //g_signal_connect(G_OBJECT(m_pgtkwidget), "enter-notify-happening", G_CALLBACK(on_enter_notify_event), this);

            //g_signal_connect(G_OBJECT(m_pgtkwidget), "window-state-happening", G_CALLBACK(on_window_state_event), this);
            // Connect to the "notify::visible" signal to detect minimization (hiding)

            //if(GTK_IS_WINDOW(m_pgtkwidget))
            {

               information() << "Going to connect notify::visible";
               g_signal_connect(m_pgtkwidget, "notify::visible", G_CALLBACK(on_window_visibility_changed), this);

            if(GTK_IS_WINDOW(m_pgtkwidget))
            {
               // Connect to notify::is-maximized signal to track maximization changes
               information() << "Going to connect notify::maximized";
               g_signal_connect(m_pgtkwidget, "notify::maximized", G_CALLBACK(on_maximize_notify), this);

              }

               information() << "Going to connect map";
               g_signal_connect(m_pgtkwidget, "map", G_CALLBACK(on_window_map), this);

               information() << "Going to connect realize";
               g_signal_connect(m_pgtkwidget, "realize", G_CALLBACK(on_window_realize), this);

            }

            // Set happenings to capture motion and button happenings
            // gtk_widget_set_events(m_pgtkwidget,
            //    GDK_BUTTON_PRESS_MASK
            //    | GDK_BUTTON_RELEASE_MASK
            //    | GDK_POINTER_MOTION_MASK
            //    | GDK_STRUCTURE_MASK);

            if (GTK_IS_WINDOW(m_pgtkwidget))
            {

               information() << "Going to create_system_menu";
               auto psystemmenu = m_pacmeuserinteraction->create_system_menu(false);

               if (psystemmenu)
               {

                  for (auto& pitem : *psystemmenu)
                  {

                     if (pitem->m_strAtom.has_character() && !pitem->m_strAtom.begins("***"))
                     {

                        auto action = g_simple_action_new(pitem->m_strAtom, NULL);

                        information() << "Going to connect activate for \"" << pitem->m_strAtom << "\".";
                        g_signal_connect(action, "activate", G_CALLBACK(on_window_simple_action), this);

                        information() << "Going to g_action_map_add_action for \"" << pitem->m_strAtom << "\".";
                        g_action_map_add_action(G_ACTION_MAP(m_pgtkwidget), G_ACTION(action));

                     }

                  }

               }

            }

            //if(GTK_IS_WINDOW_HANDLE(m_pgtkwidget))
            {

               information() << "Going to gtk_widget_realize";

               //gtk_widget_realize(m_pgtkwidget);

            }

         }


         void window::_enable_mouse_wheel_messages()
         {

            if (!m_pgtkeventcontrollerScroll)
            {

               // Create a scroll event controller and attach it to the label

               // Capture before GtkWindowHandle/gestures can consume wheel
               // events. Do NOT set GTK_EVENT_CONTROLLER_SCROLL_DISCRETE: on X11
               // high-resolution / smooth wheels (e.g. libinput hi-res wheel,
               // VMware USB Mouse Tablet, touchpads) emit continuous deltas that
               // DISCRETE can drop; _on_gtk_scroll accumulates fractional steps.
               m_pgtkeventcontrollerScroll = gtk_event_controller_scroll_new(
                  GTK_EVENT_CONTROLLER_SCROLL_VERTICAL);
               gtk_event_controller_set_propagation_phase(m_pgtkeventcontrollerScroll, GTK_PHASE_CAPTURE);

               g_signal_connect(m_pgtkeventcontrollerScroll, "scroll", G_CALLBACK(on_scroll), this);

               gtk_widget_add_controller(m_pdrawingarea, m_pgtkeventcontrollerScroll);
               information() << "GTK4 mouse wheel controller installed (capture, vertical)";

            }

         }


         void window::_on_window_visibility_changed(GObject* object, GParamSpec* pspec)
         {

         auto pwidget = m_pgtkwidget;

gboolean visible = gtk_widget_get_visible(pwidget);
gboolean mapped  = gtk_widget_get_mapped(pwidget);
gboolean realized = gtk_widget_get_realized(pwidget);

information()
   << "visible=" << (visible != FALSE)
   << ", mapped=" << (mapped != FALSE)
   << ", realized=" << (realized != FALSE);

         }


         void window::_on_toplevel_compute_size(GdkToplevel* self, GdkToplevelSize* size)
         {


         }


         void window::_on_display_change(::e_display edisplay)
         {


         }


         GMenu* window::_create_system_menu()
         {

            m_psystemmenu = m_pacmeuserinteraction->create_system_menu();

            // Create a GMenu that will be used by the popover
            auto* pmenu = g_menu_new();
            const_char_pointer pszDisplayHint = nullptr;
            //const_char_pointer pszDisplayHint = "horizontabuttons";
            //const_char_pointer pszDisplayHint = "circular-bul-ttons";
            //const_char_pointer pszDisplayHint = "inline-buttons";
            // // Create a section in the menu
            GMenu* pmenuSection = nullptr;

            GMenuItem* pitemSection = nullptr;
            // auto pitemSection = g_menu_item_new_section(NULL, G_MENU_MODEL(pmenuSection));
            // GVariant* variant2 = g_variant_new_string(scopedstrDisplayHint);
            // g_menu_item_set_attribute_value(pitemSection, "display-hint", variant2);
            // g_menu_append_item(pmenu, pitemSection);
            // g_object_unref(pmenuSection);
            // Add "Option 1" to the GMenu
            // auto * pitem1 = g_menu_item_new("Take Screenshot", "win.take_screenshot");
            // g_menu_append_item(pmenuSection, pitem1);
            // g_object_unref(pitem1);

            // Add "Option 2" to the GMenu


            //for(::collection::index i = 0; i < m_straSystemMenuAtom.size(); i++)
            for (auto pitem : *m_psystemmenu)
            {

               ::string strName = pitem->m_strName;
               ::string strAtom = pitem->m_strAtom;
               pitem->m_pWindowingImplWindow = this;
               bool bSeparator = strAtom == "(separator)";
               if (bSeparator || pmenuSection == nullptr)
               {
                  pmenuSection = g_menu_new();
                  pitemSection = g_menu_item_new_section(NULL, G_MENU_MODEL(pmenuSection));

                  if (pszDisplayHint)
                  {

                     GVariant* variant2 = g_variant_new_string(pszDisplayHint);

                     g_menu_item_set_attribute_value(pitemSection, "display-hint", variant2);

                  }


                  g_menu_append_item(pmenu, pitemSection);


                  g_object_unref(pmenuSection);
                  if (bSeparator)
                  {

                     continue;

                  }
               }
               if (strAtom.is_empty())
               {
                  auto* pitem = g_menu_item_new(strName, NULL);
                  g_menu_append_item(pmenuSection, pitem);
                  g_object_unref(pitem);
               }
               else if (strAtom.begins_eat("***"))
               {
                  auto* pitem = g_menu_item_new(nullptr, nullptr);
                  GVariant* variant = g_variant_new_string(strAtom);
                  g_menu_item_set_attribute_value(pitem, "custom", variant);
                  //g_variant_unref(variant);
                  g_menu_append_item(pmenuSection, pitem);
                  g_object_unref(pitem);

               }
               else
               {
                  auto* pitem = g_menu_item_new(strName, "win." + strAtom);
                  g_menu_append_item(pmenuSection, pitem);
                  g_object_unref(pitem);
               }
            }

            // auto * pitem3 = g_menu_item_new("Maximize", "win.maximize");
            // g_menu_append_item(pmenuSection, pitem3);
            // g_object_unref(pitem2);
            //
            // auto * pitem4 = g_menu_item_new("Move", "win.move");
            // g_menu_append_item(pmenuSection, pitem4);
            // g_object_unref(pitem2);
            //
            // auto * pitem5 = g_menu_item_new("Size", "win.size");
            // g_menu_append_item(pmenuSection, pitem5);
            // g_object_unref(pitem2);

            //g_menu_freeze(pmenu);

            return pmenu;

         }


         void
         window::_on_window_button_pressed(::operating_system::a_system_menu_item* pitem, GtkGestureClick* pgesture,
                                           int n_press, double x, double y)
         {

            if (n_press == 1)
            {

               guint button = gtk_gesture_single_get_current_button(GTK_GESTURE_SINGLE(pgesture));

               GdkEventSequence* sequence = gtk_gesture_get_last_updated_sequence(GTK_GESTURE(pgesture));

               GdkEvent* happening = gtk_gesture_get_last_event(GTK_GESTURE(pgesture), sequence);

               guint32 timestamp = gdk_event_get_time(happening);

               if (pitem->m_strAtom == "***move")
               {

                  gtk_gesture_set_state(GTK_GESTURE(pgesture), GTK_EVENT_SEQUENCE_CLAIMED);

                  GdkEventSequence* sequence = gtk_gesture_get_last_updated_sequence(GTK_GESTURE(pgesture));

                  // Get the GdkEvent from the sequence
                  GdkEvent* happening = gtk_gesture_get_last_event(GTK_GESTURE(pgesture), sequence);

                  guint32 timestamp = gdk_event_get_time(happening);

                  auto pgdkdisplay = gtk4_display()->m_pgdkdisplay;

                  GdkSeat* pgdkseat = gdk_display_get_default_seat(pgdkdisplay);

                  // Get the default pointer device (e.g., mouse)
                  GdkDevice* pgdkdevicePointer = gdk_seat_get_pointer(pgdkseat);

                  m_pointCursor2.x = m_sizeOnSizeRestored.cx / 2;
                  m_pointCursor2.y = m_sizeOnSizeRestored.cy / 2;


                  auto* pwidget = (GtkWidget*)pitem->m_pWidgetImpl;

                  auto ppopover = GTK_POPOVER(gtk_widget_get_ancestor(pwidget, GTK_TYPE_POPOVER_MENU));

                  gtk_widget_set_visible(GTK_WIDGET(ppopover), false);

                  gtk_popover_popdown(ppopover);

                  preempt(100_ms);

                  GdkSurface* surface = gtk_native_get_surface(gtk_widget_get_native(m_pgtkwidget));

                  gdk_toplevel_begin_move(
                     GDK_TOPLEVEL(surface),
                     pgdkdevicePointer,
                     gtk_gesture_single_get_current_button(GTK_GESTURE_SINGLE(pgesture)),
                     m_pointCursor2.x,
                     m_pointCursor2.y, timestamp);

                  gtk_event_controller_reset(GTK_EVENT_CONTROLLER(pgesture));


               }
               else if (pitem->m_strAtom == "***size")
               {
                  // m_pointCursor2.x = 4;
                  // m_pointCursor2.y = 4;
                  //
                  //
                  // pmouse->m_pointHost = m_pointCursor2;
                  //
                  // pmouse->m_pointAbsolute = m_pointCursor2;
                  // //
                  // // defer_perform_entire_resizing_process(::experience::e_frame_sizing_top_left, pmouse);
                  //
                  // auto ppopover = GTK_POPOVER(gtk_widget_get_ancestor(pwidget, GTK_TYPE_POPOVER_MENU));
                  //
                  // gtk_widget_set_visible(GTK_WIDGET(ppopover), false);
                  //
                  //
                  // //defer_perform_entire_reposition_process(pmouse);
                  // gtk_popover_popdown(ppopover);


                  gtk_gesture_set_state(GTK_GESTURE(pgesture), GTK_EVENT_SEQUENCE_CLAIMED);

                  GdkEventSequence* sequence = gtk_gesture_get_last_updated_sequence(GTK_GESTURE(pgesture));

                  // Get the GdkEvent from the sequence
                  GdkEvent* happening = gtk_gesture_get_last_event(GTK_GESTURE(pgesture), sequence);

                  guint32 timestamp = gdk_event_get_time(happening);

                  auto pgdkdisplay = gtk4_display()->m_pgdkdisplay;

                  GdkSeat* pgdkseat = gdk_display_get_default_seat(pgdkdisplay);

                  // Get the default pointer device (e.g., mouse)
                  GdkDevice* pgdkdevicePointer = gdk_seat_get_pointer(pgdkseat);

                  m_pointCursor2.x = m_sizeOnSizeRestored.cx / 2;
                  m_pointCursor2.y = m_sizeOnSizeRestored.cy / 2;

                  //
                  // pmouse->m_pointHost = m_pointCursor2;
                  //
                  // pmouse->m_pointAbsolute = m_pointCursor2;
                  //
                  //


                  //auto ppopover = GTK_POPOVER(gtk_widget_get_ancestor(pwidget, GTK_TYPE_POPOVER_MENU));

                  //gtk_widget_set_visible(GTK_WIDGET(ppopover), false);
                  auto* pwidget = (GtkWidget*)pitem->m_pWidgetImpl;
                  auto ppopover = GTK_POPOVER(gtk_widget_get_ancestor(pwidget, GTK_TYPE_POPOVER_MENU));

                  gtk_widget_set_visible(GTK_WIDGET(ppopover), false);


                  //defer_perform_entire_reposition_process(pmouse);
                  gtk_popover_popdown(ppopover);

                  preempt(100_ms);

                  GdkSurface* surface = gtk_native_get_surface(gtk_widget_get_native(m_pgtkwidget));
                  gdk_toplevel_begin_resize(
                     GDK_TOPLEVEL(surface),
                     GDK_SURFACE_EDGE_NORTH_WEST,
                     pgdkdevicePointer,
                     gtk_gesture_single_get_current_button(GTK_GESTURE_SINGLE(pgesture)),
                     m_pointCursor2.x,
                     m_pointCursor2.y, timestamp);

                  gtk_event_controller_reset(GTK_EVENT_CONTROLLER(pgesture));


               }

            }

         }


         void
         window::_on_window_button_released(::operating_system::a_system_menu_item* pitem, GtkGestureClick* pgesture,
                                            int n_press, double x, double y)
         {

            if (n_press == 1)
            {
               guint button = gtk_gesture_single_get_current_button(GTK_GESTURE_SINGLE(pgesture));

               GdkEventSequence* sequence = gtk_gesture_get_last_updated_sequence(GTK_GESTURE(pgesture));

               // Get the GdkEvent from the sequence
               GdkEvent* happening = gtk_gesture_get_last_event(GTK_GESTURE(pgesture), sequence);

               guint32 timestamp = gdk_event_get_time(happening);


               if (pitem->m_strAtom == "***move")
               {


                  m_pointCursor2.x = m_sizeOnSizeRestored.cx / 2;
                  m_pointCursor2.y = m_sizeOnSizeRestored.cy / 2;


               }
               else if (pitem->m_strAtom == "***size")
               {
                  m_pointCursor2.x = 4;
                  m_pointCursor2.y = 4;

                  //
                  // pmouse->m_pointHost = m_pointCursor2;
                  //
                  // pmouse->m_pointAbsolute = m_pointCursor2;
                  //
                  // defer_perform_entire_resizing_process(::experience::e_frame_sizing_top_left, pmouse);
               }

            }

         }


         void window::defer_show_system_menu(::user::mouse* pmouse)
         {

            int x = pmouse->m_pointHost.x;
            int y = pmouse->m_pointHost.y;

#if !defined(FEDORA_LINUX) && !defined(SUSE_LINUX)

::pointer<window> pthis = this;

            main_post([pthis, x, y]()
            {

               pthis->_gtk_show_system_menu(x, y);

            });

#else

::pointer<window> pthis = this;
            application()->post([pthis, x, y]()
            {
               at_end_of_scope
               {

                  preempt(200_ms);
                  pthis->m_bInhibitQueueDraw = false;

               };

               pthis->m_bInhibitQueueDraw = true;

               preempt(200_ms);

               pthis->main_send([pthis, x, y]()
               {

                  pthis->_gtk_show_system_menu(x, y);

               });

            });

#endif

         }


         void window::_gtk_show_system_menu(int x, int y)
         {

            auto* widget = m_pdrawingarea;

            ////gtk_widget_realize(m_pgtkwidget);


            auto* pmenu = _create_system_menu();

            auto ppopover = gtk_popover_menu_new_from_model(G_MENU_MODEL(pmenu));

            GdkRectangle r;
            r.width = 16;
            r.height = 16;
            r.x = x - r.width / 2;
            r.y = y - r.height / 2;

            gtk_popover_set_has_arrow(GTK_POPOVER(ppopover), false);

            //gtk_popover_set_autohide(GTK_POPOVER(ppopover), false);

            gtk_popover_set_pointing_to(GTK_POPOVER(ppopover), &r);

            //gtk_popover_set_offset(GTK_POPOVER(ppopover), x + r.width, y + r.height);

            gtk_popover_set_position(GTK_POPOVER(ppopover), GTK_POS_BOTTOM);

            //gtk_widget_set_parent(ppopover, m_pdrawingarea);
            gtk_widget_set_parent(ppopover, m_pgtkwidget);


            //gtk_widget_realize(m_pgtkwidget);
            //gtk_widget_realize(ppopover);


            //main_post([this, ppopover]()
            //{
            //gtk_popover_present(GTK_POPOVER(ppopover));

            auto pbox = gtk_widget_get_first_child(ppopover);

            // //
            // //
            // //
            // int min_width = 250, width = 250;
            // int min_height = 100, height = 100;
            // gtk_widget_set_size_request(ppopover, 250, min_height);
            // // gtk_widget_realize(pmenuContent);
            // gtk_widget_measure(pbox, GTK_ORIENTATION_HORIZONTAL, -1, &min_width, &width, NULL, NULL);
            // width += 100;
            // gtk_widget_measure(pbox, GTK_ORIENTATION_VERTICAL, width, &min_height, &height, NULL, NULL);
            // GtkAllocation allocation = {0, 0, width, height};
            // gtk_widget_size_allocate(ppopover, &allocation, -1);
            // gtk_widget_size_allocate(pbox, &allocation, -1);
            // // //if(height > min_height)
            // {
            //
            //    gtk_widget_set_size_request(pbox, (double)width * 1.08, (double)height * 1.08);
            //    gtk_widget_set_size_request(ppopover, (double)width * 1.15, (double)height * 1.15);
            // }

            //gtk_widget_realize(ppopover);


            GObject* objectContent = G_OBJECT(pbox);
            GType typeContent = G_OBJECT_TYPE(objectContent);
            const_char_pointer type_nameContent = g_type_name(typeContent);

            GtkWidget* abuttontemplate = nullptr;
            GtkWidget* abuttontemplatechild = nullptr;

            auto p = pbox;
            bool bGiz = false;
            while (p != nullptr)
            {
               auto pobject = G_OBJECT(p);
               GType type = G_OBJECT_TYPE(pobject);
               const_char_pointer type_name = g_type_name(type);
               if (g_strcmp0(type_name, "GtkModelButton") == 0)
               {

                  break;
               }
               else if (g_strcmp0(type_name, "GtkGizmo") == 0)
               {
                  bGiz = true;
                  break;
               }
               else
               {
                  p = gtk_widget_get_first_child(p);
               }
               // if (g_strcmp0(type_name, "GtkBox") == 0)
               // {
               //    break;
               // }

            }

            if (p)
            {

               auto pbutton = GTK_WIDGET(p);

               if (pbutton)
               {

                  abuttontemplate = pbutton;
                  abuttontemplatechild = gtk_widget_get_first_child(pbutton);

               }
            }


            GtkCssProvider* provider = gtk_css_provider_new();

            ::string strCss = "button {"
                                             //"  border-width: 0;"
                                             //"  padding-left: 8px;"
                                             //"  background-color: rgba(0, 0, 0, 0.0);"
                                             "  transition: none;"
                                             "}";
#if GTK_CHECK_VERSION(4, 12, 0)

            gtk_css_provider_load_from_string(provider,
               strCss);

#else

            gtk_css_provider_load_from_data(provider,
               strCss.c_str(), strCss.size());

#endif

//            //
//            // // Load CSS data to remove the border and padding from the button
//            gtk_css_provider_load_from_string(provider,
//                                              "button {"
//                                              //"  border-width: 0;"
//                                              //"  padding-left: 8px;"
//                                              //"  background-color: rgba(0, 0, 0, 0.0);"
//                                              "  transition: none;"
//                                              "}");

            // // Apply the CSS to the button's style context
            //
            int iWindowButtonPress = 0;
            for (auto pitem : *m_psystemmenu)
            {
               ::string strAtom = pitem->m_strAtom;
               ::string strName = pitem->m_strName;

               if (strAtom.begins_eat("***"))
               {
                  GtkWidget* pbutton = nullptr;

                  // if(bGiz)
                  // {
                  //    pbutton = subclassed_gizmo_new();
                  // }
                  // else
                  {
                     pbutton = subclassed_model_button_new();

                  }

                  gtk_button_set_label(GTK_BUTTON(pbutton), strName);

                  //gtk_menu_button_set_label(GTK_MENU_BUTTON(pbutton), strName);
                  //g_signal_connect(button1, "clicked", G_CALLBACK(on_button_clicked), "Option 1");
                  //gtk_widget_set_visible(pmenubutton, true);
                  //             auto * menu_item1 = gtk_button_new_with_label("Option 1");
                  //copy_button_style(abuttontemplate, pbutton);
                  auto plabel = gtk_button_get_child(GTK_BUTTON(pbutton));


                  auto ppTemplate = gtk_widget_get_css_classes(abuttontemplate);
                  gtk_widget_set_css_classes(GTK_WIDGET(pbutton), (const_char_pointer *)ppTemplate);
                  // auto ppT = gtk_widget_get_css_name(abuttontemplate);
                  // auto pOld = gtk_widget_get_css_name(GTK_WIDGET(pbutton));
                  // g_object_set(pbutton, "css-name", ppT, NULL);
                  // auto pNew = gtk_widget_get_css_name(GTK_WIDGET(pbutton));
                  if (abuttontemplatechild)
                  {
                     auto ppTemplateChild = gtk_widget_get_css_classes(abuttontemplatechild);
                     gtk_widget_set_css_classes(plabel, (const_char_pointer *)ppTemplateChild);
                  }
                  // auto ppTC = gtk_widget_get_css_name(abuttontemplatechild);
                  // auto pLOld = gtk_widget_get_css_name(plabel);
                  // g_object_set(plabel, "css-name", ppTC, NULL);
                  // auto pLNew = gtk_widget_get_css_name(plabel);

                  //GtkStyleContext *context = gtk_widget_get_style_context(pbutton);
                  //gtk_style_context_add_provider(context, GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_USER);
                  //gtk_widget_set_hexpand(pbutton, TRUE);

                  // Get the label from the button
                  //m_windowbuttonpresseda[iWindowButtonPress].m_pwidget = pbutton;
                  pitem->m_pWidgetImpl = GTK_WIDGET(pbutton);
                  GtkGesture* gesture = gtk_gesture_click_new();
                  gtk_gesture_single_set_button(GTK_GESTURE_SINGLE(gesture), 1); // Left mouse button
                  g_signal_connect(gesture, "pressed", G_CALLBACK(on_window_button_pressed), pitem.m_p);
                  //g_signal_connect(gesture, "released", G_CALLBACK(on_window_button_released), m_windowbuttonpresseda + iWindowButtonPress);
                  //
                  // // Add the gesture to the menu button
                  gtk_widget_add_controller(GTK_WIDGET(pbutton), GTK_EVENT_CONTROLLER(gesture));


                  // Set the horizontal alignment of the label to the left
                  gtk_widget_set_halign(plabel, GTK_ALIGN_START);

                  gtk_popover_menu_add_child(GTK_POPOVER_MENU(ppopover), GTK_WIDGET(pbutton), strAtom);
                  //  gtk_box_append(GTK_BOX(pbox), pbutton);
                  iWindowButtonPress++;
               }
               // if(iWindowButtonPress >= (sizeof(m_windowbuttonpresseda)/sizeof(m_windowbuttonpresseda[0])))
               // {
               //
               //    break;
               //
               // }
            }
            //
            // //gtk_widget_set_parent(GTK_WIDGET(pbox), ppopover);
            //
            // gtk_popover_set_child(GTK_POPOVER(ppopover), pbox);

            //g_object_unref(pmenu);


            //int min_height = 100;

            //

            //gtk_widget_realize(ppopover);
            //gtk_popover_present(GTK_POPOVER(ppopover));

            //main_post([this, ppopover, pbox]()
            // {
            //
            //
            //
            int min_width = 250, width = 250;
            int min_height = 100, height = 100;
            gtk_widget_set_size_request(ppopover, 250, min_height);
            // gtk_widget_realize(pmenuContent);
            gtk_widget_measure(pbox, GTK_ORIENTATION_HORIZONTAL, -1, &min_width, &width, NULL, NULL);
            width += 100;
            gtk_widget_measure(pbox, GTK_ORIENTATION_VERTICAL, width, &min_height, &height, NULL, NULL);
            GtkAllocation allocation = {0, 0, width, height};
            gtk_widget_size_allocate(ppopover, &allocation, -1);
            //gtk_widget_size_allocate(pbox, &allocation, -1);
            // //if(height > min_height)
            {

               gtk_widget_set_size_request(pbox, (double)width * 1.08, (double)height * 1.08);
               gtk_widget_set_size_request(ppopover, (double)width * 1.15, (double)height * 1.15);
            }

            //gtk_widget_realize(ppopover);

            ///main_post([this, ppopover]()
            //{

               information() << "before gtk_popover_popup";
               gtk_popover_popup(GTK_POPOVER(ppopover));
               information() << "after gtk_popover_popup";
               //gtk_widget_set_visible(ppopover, true);

            //});

         //});
      // }
      //
      //
      // );

//         gtk_widget_queue_draw(m_pgtkwidget);

  //    }


      //);

   }


   void window::_destroy_window()
   {


if (m_pgtkwidget)
{
   g_signal_handlers_disconnect_by_data(
      m_pgtkwidget,
      this);
}

if (m_pdrawingarea)
{
   g_signal_handlers_disconnect_by_data(
      m_pdrawingarea,
      this);
}

if (m_pgtkgestureClick)
{
   g_signal_handlers_disconnect_by_data(
      m_pgtkgestureClick,
      this);
}

if (m_pgtkeventcontrollerKey)
{
   g_signal_handlers_disconnect_by_data(
      m_pgtkeventcontrollerKey,
      this);
}
      // if (m_pgtkgestureClick)
      // {

      //    g_object_unref(G_OBJECT(m_pgtkgestureClick));

      //    m_pgtkgestureClick = nullptr;

      // }

      auto pgtkwidget = m_pgtkwidget;

      if(::is_null(pgtkwidget))
      {

         return;

      }

      m_pgtkwidget = nullptr;
      m_pdrawingarea = nullptr;

      if (GTK_IS_POPOVER(pgtkwidget))
      {

         // Hide and then destroy the popover
         gtk_popover_popdown(GTK_POPOVER(pgtkwidget));
         gtk_widget_unparent(pgtkwidget);
         g_object_unref(G_OBJECT(pgtkwidget));

      }
      else if (GTK_IS_WINDOW(pgtkwidget))
      {

         //gtk_window_close(GTK_WINDOW(pgtkwidget));      
         gtk_window_destroy(GTK_WINDOW(pgtkwidget));

      }

   }


   void window::destroy_window()
   {

      main_send([this]()
      {

         _destroy_window();

      });

      destroy();

   }


   void window::destroy()
   {

      ::acme::windowing::window::destroy();

   }


   bool window::is_window_zoomed()
   {

      bool bIsWindowMaximized = false;

      main_send([this, &bIsWindowMaximized]()
      {

         if (GTK_IS_WINDOW(m_pgtkwidget))
         {

            auto is_maximized = gtk_window_is_maximized(GTK_WINDOW(m_pgtkwidget));

            bIsWindowMaximized = is_maximized != FALSE;

         }

      });

      return bIsWindowMaximized;

   }


   void window::window_minimize()
   {


   }


   void window::window_full_screen()
   {


   }


   void window::__activate_window(bool bNormalPriority)
   {

      information() << "::windowing_wayland::window::__activate_window bNormalPriority : " << bNormalPriority;

   }


   void window::__map()
   {

   show_window(::user_interface::e_show_window_show_normal);

      /*main_send([this]()
      {
      
      
                                                                            
                                                                            
                                          auto pwidget = pthis->m_pgtkwidget
                                          
         //if (GTK_IS_POPOVER(m_pgtkwidget))
         {

            // gtk_popover_popup(GTK_POPOVER(m_pgtkwidget));

         }
         //else if(GTK_IS_WINDOW(m_pgtkwidget))
         {

            informationf("gtk4::acme::windowing:window::__map Going to set widget(0x%016x) visible", m_pgtkwidget);

            gtk_widget_set_visible(m_pgtkwidget, true);

         }

      });
                     */
   }


         void window::__unmap()
         {

            main_send([this]()
                      {

                         if (GTK_IS_POPOVER(m_pgtkwidget))
                         {

                            gtk_popover_popdown(GTK_POPOVER(m_pgtkwidget));

                         }
                         else if (GTK_IS_WINDOW(m_pgtkwidget))
                         {

                            gtk_widget_set_visible(m_pgtkwidget, false);
                            //gtk_window_close(GTK_WINDOW(m_pgtkwidget));

                         }

                      });

         }


   bool window::is_window_visible()
   {

      bool bIsWindowVisible = false;

      main_send([this, &bIsWindowVisible]()
      {

         if (GTK_IS_WIDGET(m_pgtkwidget))
         {

            gboolean is_visible = gtk_widget_get_visible(m_pgtkwidget);

            bIsWindowVisible = is_visible != FALSE;

         }

      });

      return bIsWindowVisible;

   }


   bool window::defer_perform_entire_reposition_process(::user::mouse* pmouse)
   {

      auto pdisplay = gtk4_display();

      guint button;

      if (::is_null(pmouse))
      {

         button = 0;

      }
      else
      {

         button = as_guint_button(pmouse->m_keystate.m_ekeystate);

      }

      guint32 timestamp;

      if (::is_null(pmouse))
      {

         timestamp = GDK_CURRENT_TIME;

      }
      else
      {

         timestamp = pmouse->m_iTimestamp;

      }

      if (!GTK_IS_WINDOW(m_pgtkwidget))
      {

         return false;

      }

      auto toplevel = gtk_native_get_surface(GTK_NATIVE(m_pgtkwidget));

      auto pgdkdisplay = pdisplay->m_pgdkdisplay;

      GdkSeat* pgdkseat = gdk_display_get_default_seat(pgdkdisplay);

      GdkDevice* pgdkdevicePointer = gdk_seat_get_pointer(pgdkseat);

      double x;

      double y;

      if (::is_null(pmouse))
      {

         x = gtk_widget_get_width(m_pgtkwidget);

         y = gtk_widget_get_height(m_pgtkwidget);

         x /= 2.0;

         y /= 2.0;

      }
      else
      {

         x = pmouse->m_pointHost.x;

         y = pmouse->m_pointHost.y;

      }

      gdk_toplevel_begin_move(GDK_TOPLEVEL(toplevel), pgdkdevicePointer, button, x, y, timestamp);

      return true;

   }


   bool window::defer_perform_entire_resizing_process(const ::experience::e_frame & eframeSizing,
                                                      ::user::mouse* pmouse)
   {

      auto pdisplay = gtk4_display();

      guint button;

      if (::is_null(pmouse))
      {

         button = 1;

      }
      else
      {

         button = as_guint_button(pmouse->m_keystate.m_ekeystate);

      }

      guint32 timestamp;

      if (::is_null(pmouse))
      {

         timestamp = GDK_CURRENT_TIME;

      }
      else
      {

         timestamp = pmouse->m_iTimestamp;

      }

      if (!GTK_IS_WINDOW(m_pgtkwidget))
      {

         return false;

      }

      auto toplevel = gtk_native_get_surface(GTK_NATIVE(m_pgtkwidget));

      auto pgdkdisplay = pdisplay->m_pgdkdisplay;

      GdkSeat* pgdkseat = gdk_display_get_default_seat(pgdkdisplay);

      GdkDevice* pgdkdevicePointer = gdk_seat_get_pointer(pgdkseat);

      auto gdksurfacedge = as_gdk_surface_edge(eframeSizing);

      double x;

      double y;

      if (::is_null(pmouse))
      {

         x = 8;

         y = 8;

      }
      else
      {

         x = pmouse->m_pointHost.x;

         y = pmouse->m_pointHost.y;

      }

      gdk_toplevel_begin_resize(GDK_TOPLEVEL(toplevel), gdksurfacedge, pgdkdevicePointer, button, x, y,
                                timestamp);

      return true;

   }


   ::gtk4::acme::windowing::display* window::gtk4_display()
   {

      return dynamic_cast<::gtk4::acme::windowing::display*>(gtk4_acme_windowing()->acme_display());

   }


   void window::_on_simple_key_message(::user::e_key ekey, ::user::enum_message emesssage)
   {


   }


   void window::_on_text_composition(const ::scoped_string& scopedstrText)
   {


   }


   void window::_on_windowing_close_window()
   {


   }


   gboolean window::_on_window_close_request(GtkWindow * pgtkwindow)
   {

      return FALSE;

   }


   ::particle* window::get_interface_client_particle() // m_pwindow->m_puserinteraction
   {

      return m_pacmeuserinteraction;

   }


   void window::set_window_width(int iWidth) // m_sizeWindow.cx
   {

      m_sizeWindow.cx = iWidth;

   }


   void window::set_window_height(int iHeight) // m_sizeWindow.cy
   {

      m_sizeWindow.cy = iHeight;

   }


   ::i32_size window::get_window_size() // m_sizeWindow
   {

      return m_sizeWindow;

   }


   void window::_on_size(int cx, int cy)
   {

      informationf("set_interface_client_size %d, %d", cx, cy);

      set_interface_client_size({cx, cy});

   }


   void window::_on_geometry_change()
   {

      if (gtk4_display()->is_x11())
      {

         if (system()->acme_windowing()->get_ewindowing() != ::windowing::e_windowing_wayland)
         {

            ::pointer<::acme::user::interaction> pacmeuserinteraction = m_pacmeuserinteraction;

            if (pacmeuserinteraction)
            {

               pacmeuserinteraction->set_rectangle(this->get_window_rectangle());

            }

         }

      }

   }


   void window::set_interface_client_size(const ::i32_size& sizeWindow) // set_size
   {

      m_sizeWindow = sizeWindow;

      i32_rectangle rClient;

      rClient = m_pacmeuserinteraction->get_client_rectangle();

      auto window = m_pgtkwidget;

      auto w = rClient.width();

      auto h = rClient.height();

      nano()->graphics();

      constructø(m_pnanographicscontext);

      m_pnanographicscontext->create(rClient.size());

   }


   bool window::is_window_stored_iconic()
   {

      return false;

   }


   void window::window_maximize()
   {

      main_send([this]()
      {

         information() << "gtk4::acme::windowing::window::window_maximize";

         m_timeHoverNoiseSuppression.Now();

         gtk_window_maximize(GTK_WINDOW(m_pgtkwidget));

      });

   }


   void window::window_restore()
   {

   }


   void window::on_window_deiconified()
   {


   }


   void window::on_window_activated()
   {


   }


   void window::on_window_iconified()
   {


   }


   void window::on_window_deactivated()
   {


   }


   ::acme::windowing::display* window::get_display()
   {

      return system()->acme_windowing()->acme_display();

   }


   void window::_on_cairo_draw(GtkWidget* widget, cairo_t* cr, const ::i32_size & sizeDraw)
   {

      informationf("::gtk4::acme::windowing::window::_on_cairo_draw m_sizeWindow %d, %d", m_sizeWindow.cx, m_sizeWindow.cy);
  informationf(
      "_on_cairo_draw actual size %d, %d, cached size %d, %d",
      sizeDraw.cx,
      sizeDraw.cy,
      m_sizeWindow.cx,
      m_sizeWindow.cy);

   if (sizeDraw.cx <= 0 || sizeDraw.cy <= 0)
   {

      return;

   }

   //cairo_save(cr);

   //cairo_set_source_rgb(cr, 0.2, 0.6, 0.8);
   //cairo_paint(cr);

   //cairo_restore(cr);

   //return;
   m_pnanographicscontext->attach(
      cr,
      sizeDraw,
      0);


      //m_pnanographicscontext->attach(cr, sizeDraw, 0);

      at_end_of_scope
            {

               m_pnanographicscontext->detach(0);

            };

      m_pnanographicscontext->on_begin_draw();

      ::pointer<::micro::elemental> pelemental = m_pacmeuserinteraction;




      if (pelemental)
      {

        pelemental->m_rectangle.set_top_left(m_pointWindow);
        pelemental->m_rectangle.set_size(m_sizeWindow);
        //m_pnanographicscontext->clear(
          //  ::argb(120, 100, 160, 200)); // Adapt constructor: opaque red

         pelemental->draw_background(m_pnanographicscontext);

         pelemental->draw_foreground(m_pnanographicscontext);

      }

      m_pnanographicscontext->on_end_draw();

//      auto pixmap = m_pnanographicscontext->pixmap();

  //    auto psurface = cairo_surface_for_pixmap(pixmap);

    //  cairo_set_source_surface(cr, psurface, 0., 0.);

//      cairo_set_operator(cr, CAIRO_OPERATOR_SOURCE);

  //    cairo_paint(cr);

    //  cairo_surface_destroy(psurface);

   }


   void window::on_initialize_particle()
   {

      ::acme::windowing::window::on_initialize_particle();

   }


   void window::on_char(int iChar)
   {


   }


   bool window::is_active_window()
   {

      return true;

   }


   void window::create_window(::enum_parallelization eparallelization)
   {

      main_call(eparallelization, [this]()
      {

         auto r = m_pacmeuserinteraction->get_window_rectangle();

         m_pointWindow = r.top_left();

         m_sizeWindow = r.size();

         informationf("right now (1) m_sizeWindow is %d, %d", m_sizeWindow.cx, m_sizeWindow.cy);

         _create_window();

         information() << "window::create size configure : " << m_sizeWindow;

      });

   }


   void window::_show_window()
   {

      __map();

      redraw();

   }


   void window::_hide_window()
   {

      __unmap();

   }


   void window::set_active_window()
   {


   }


   void window::_update_window()
   {

      if (m_pnanographicscontext)
      {

         m_pnanographicscontext->on_begin_draw();

         ::pointer<::micro::elemental> pelemental = m_pacmeuserinteraction;

         if (pelemental)
         {

            pelemental->draw_background(m_pnanographicscontext);

            pelemental->draw_foreground(m_pnanographicscontext);

         }

         m_pnanographicscontext->on_end_draw();

      }

   }


   void window::redraw()
   {
      ::pointer<window> hold = this;
      main_post([hold]()
      {
         if (hold->m_bInhibitQueueDraw) return;

         // GTK4 caches the drawing area's render node. Invalidating only its
         // toplevel leaves custom controls showing their previous state.
         auto ptarget = hold->m_pdrawingarea ? hold->m_pdrawingarea : hold->m_pgtkwidget;
         if (GTK_IS_WIDGET(ptarget)) gtk_widget_queue_draw(ptarget);
      });
   }


   void window::set_mouse_capture()
   {

     system()->acme_windowing()->m_pacmewindowingwindowMouseCapture = this;

   }


   void window::release_mouse_capture()
   {

     if(system()->acme_windowing()->m_pacmewindowingwindowMouseCapture == this)
     {

        system()->acme_windowing()->m_pacmewindowingwindowMouseCapture =nullptr;

     }


   }


   ::i32_rectangle window::get_window_rectangle_unlocked()
   {

information("window::get_window_rectangle_unlocked");

   GtkWidget * pwidget = m_pgtkwidget;

   if (!pwidget || !GTK_IS_WIDGET(pwidget))
   {

      return {};

   }

   // On Wayland, or before the native surface exists, this is the
   // best position available to the application.
   int x = m_pointWindow.x;
   int y = m_pointWindow.y;

int cx = gtk_widget_get_width(pwidget);
int cy = gtk_widget_get_height(pwidget);

informationf(
   "gtk widget allocation cx, cy %d, %d",
   cx,
   cy);

// The GtkWindow may have no useful allocation during the initial
// map/configure sequence.
if (cx <= 0)
{

   cx = m_sizeWindow.cx;

}

if (cy <= 0)
{

   cy = m_sizeWindow.cy;

}

if (cx <= 0)
{

   cx = m_sizeOnSizeRestored.cx;

}

if (cy <= 0)
{

   cy = m_sizeOnSizeRestored.cy;

}

   informationf("window::get_window_rectangle_unlocked cx, cy %d, %d", cx, cy);

   GtkNative * pnative = gtk_widget_get_native(pwidget);

   if (!pnative)
   {

   information("window::get_window_rectangle_unlocked ret(1)");

      return {x, y, x + cx, y + cy};

   }

   GdkSurface * psurface = gtk_native_get_surface(pnative);

   if (!psurface || gdk_surface_is_destroyed(psurface))
   {

      return {x, y, x + cx, y + cy};

   }

   // Prefer the native surface size. This is reported in GTK
   // application pixels, not raw device pixels.
   const int cxSurface = gdk_surface_get_width(psurface);
   const int cySurface = gdk_surface_get_height(psurface);

   if (cxSurface > 0)
   {

      cx = cxSurface;

   }

   if (cySurface > 0)
   {

      cy = cySurface;

   }

#ifdef GDK_WINDOWING_X11

   GdkDisplay * pdisplay = gdk_surface_get_display(psurface);

   if (pdisplay
      && GDK_IS_X11_DISPLAY(pdisplay)
      && GDK_IS_X11_SURFACE(psurface))
   {

      Display * pxdisplay =
         gdk_x11_display_get_xdisplay(pdisplay);

      ::Window xid =
         gdk_x11_surface_get_xid(psurface);

      if (pxdisplay && xid != None)
      {

         ::Window child = None;

         int xNative = 0;
         int yNative = 0;

         const Bool bTranslated =
            XTranslateCoordinates(
               pxdisplay,
               xid,
               DefaultRootWindow(pxdisplay),
               0,
               0,
               &xNative,
               &yNative,
               &child);

         if (bTranslated)
         {

            // Xlib coordinates are native pixels while GDK surface
            // dimensions are application pixels.
            int iScale = gdk_surface_get_scale_factor(psurface);

            if (iScale < 1)
            {

               iScale = 1;

            }

            x = xNative / iScale;
            y = yNative / iScale;

         }

      }

   }

#endif

   return {x, y, x + cx, y + cy};

   }


   void window::set_position_unlocked(const ::i32_point& point)
   {

   }


   void window::_wm_nodecorations(int iMap)
   {


   }
         void window::_on_window_is_active_change(bool bIsActive)
         {

            m_bIsActiveCached =bIsActive;
         }


void window::_on_focus_changed(bool bHasFocus)
{

            m_bHasFocusCached =bHasFocus;
}


   void window::_on_button_pressed(GtkGestureClick* pgesture, int n_press, double x, double y)
   {

      _defer_get_window_rectangle_unlocked();

      auto pmouse = create_newø<::user::mouse>();

      pmouse->m_pointHost.x = x;

      pmouse->m_pointHost.y = y;

      m_pointCursor2.x = x;

      m_pointCursor2.y = y;

      pmouse->m_pointAbsolute = m_pointCursor2;

      guint button = gtk_gesture_single_get_current_button(GTK_GESTURE_SINGLE(pgesture));

      ::pointer<::micro::elemental> pelemental = m_pacmeuserinteraction;

      if (pelemental)
      {

         if (button == 1)
         {

            information() << "LeftButtonDown";

            pelemental->fore_on_left_button_down(pmouse);

            if (pmouse->m_bRet)
            {

                  return;

            }

            pelemental->back_on_left_button_down(pmouse);

         }
         else if (button == 3)
         {

            pelemental->fore_on_right_button_down(pmouse);

            if (pmouse->m_bRet)
            {

               return;

            }

            pelemental->back_on_right_button_down(pmouse);

         }

      }

   }


   void window::_on_button_released(GtkGestureClick* pgesture, int n_press, double x, double y)
   {

      auto pmouse = create_newø<::user::mouse>();

      pmouse->m_pointHost.x = x;

      pmouse->m_pointHost.y = y;

      m_pointCursor2.x = x;

      m_pointCursor2.y = y;

      pmouse->m_pointAbsolute = m_pointCursor2;

      guint button = gtk_gesture_single_get_current_button(GTK_GESTURE_SINGLE(pgesture));

      information("gtk4::acme::windowing::window::_on_button_released btn={}", button);

      ::pointer<::micro::elemental> pelemental = m_pacmeuserinteraction;

      if (pelemental)
      {

         if (button == 1)
         {

            information() << "LeftButtonUp";

            pelemental->fore_on_left_button_up(pmouse);

            if (pmouse->m_bRet)
            {

               return;

            }

            pelemental->back_on_left_button_up(pmouse);

         }
         else if (button == 3)
         {

            pelemental->fore_on_right_button_up(pmouse);

            if (pmouse->m_bRet)
            {

               return;

            }

            pelemental->back_on_right_button_up(pmouse);
         }

      }

   }


   void window::_on_button_stopped(GtkGestureClick * pgesture)
   {

      //information("::gtk4::acme::windowing::window::_on_button_stopped");

      // A cancelled gesture must not leave a micro button looking pressed.
      ::cast<::micro::elemental> pelemental = m_pacmeuserinteraction;
      if (pelemental)
      {
         auto pmain = pelemental->micro_main_window();
         if (pmain)
         {
            pmain->m_atomLeftButtonDown = e_dialog_result_none;
            pmain->redraw();
         }
      }

   }


   void window::_on_motion_notify(GtkEventControllerMotion* pcontroller, double x, double y)
   {

      auto pmouse = create_newø<::user::mouse>();

      pmouse->m_pointHost.x = x;

      pmouse->m_pointHost.y = y;

      m_pointCursor2.x = x;

      m_pointCursor2.y = y;

      pmouse->m_pointAbsolute = m_pointCursor2;

      ::pointer<::micro::elemental> pelemental = m_pacmeuserinteraction;

      if (pelemental)
      {

         pelemental->fore_on_mouse_move(pmouse);

         if (pmouse->m_bRet)
         {

            return;

         }

         pelemental->back_on_mouse_move(pmouse);

      }

   }


   void window::_on_enter_notify(GtkEventControllerMotion* pcontroller, double x, double y)
   {


   }


         void window::show_window(::user_interface::enum_show_window eshowwindow)
         {

         ::pointer<window> pthis = this;

            main_post([pthis, eshowwindow]()
            {

               if (eshowwindow == ::user_interface::e_show_window_show_normal)
               {

auto pwidget = pthis->m_pgtkwidget;

                   pthis->information()
                              << "gtk4::acme::windowing::window::show_window";

                           if (GTK_IS_WINDOW(pwidget))
                           {

                              pthis->information()
                                 << "Calling gtk_window_present";

                              gtk_window_present(
                                 GTK_WINDOW(pwidget));

                           }
                           else if (GTK_IS_POPOVER(pwidget))
                           {

                              pthis->information()
                                 << "Calling gtk_popover_popup";

                              gtk_popover_popup(
                                 GTK_POPOVER(pwidget));

                           }
                           else
                           {

                              gtk_widget_set_visible(
                                 pwidget,
                                 TRUE);

                           }
               }
               else if (eshowwindow == ::user_interface::e_show_window_hide)
               {

                  if (GTK_IS_POPOVER(pthis->m_pgtkwidget))
                  {

                     gtk_popover_popdown(GTK_POPOVER(pthis->m_pgtkwidget));

                  }
                  else if (GTK_IS_WINDOW(pthis->m_pgtkwidget))
                  {

                    pthis->information("gtk4::acme::windowing::window::show_window gtk_widget_set_visible false");

                     gtk_widget_set_visible(pthis->m_pgtkwidget, false);
                     //gtk_window_close(GTK_WINDOW(m_pgtkwidget));

                  }

               }

            });

         }

void window::_on_drawing_area_resize(int width, int height)
{

   informationf(
      "GtkDrawingArea resize %d, %d",
      width,
      height);

   if (width <= 0 || height <= 0)
   {

      return;

   }

   //if (m_sizeWindow.cx == width
//      && m_sizeWindow.cy == height)
  // {

    //  return;

   //}

   m_sizeWindow.cx = width;
   m_sizeWindow.cy = height;
        on_window_size({width, height});
   // Recreate or resize the backing graphics resources here.
   set_interface_client_size(m_sizeWindow);

}

} // namespace windowing


} // namespace acme


} // namespace gtk4
