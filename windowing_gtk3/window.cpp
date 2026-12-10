// created by Camilo <3CamiloSasukeThomasBorregaardSoerensen
// recreated by Camilo 2021-01-28 22:20 <3TBS, Mummi and bilbo!!
// hi5 contribution...
#include "platform.h"
#include "graphics.h"
#include "icon.h"
#ifdef GDK_WINDOWING_X11
#include <gdk/gdkx.h>
#endif
#include "keyboard.h"
#include "window.h"
#include "windowing_gtk3.h"
#include "windowing.h"
#include "display.h"
#include "cursor.h"
#include "acme/constant/message.h"
#include "acme/parallelization/synchronous_lock.h"
#include "acme/prototype/geometry2d/_text_stream.h"
#include "acme/user/user/_text_stream.h"
#include "apex/platform/node.h"
#include "apex/platform/system.h"
#include "aura/graphics/graphics/buffer_item.h"
#include "aura/graphics/graphics/graphics.h"
#include "aura/message/user.h"
#include "aura/user/user/interaction_thread.h"
#include "aura/user/user/interaction_graphics_thread.h"
//#include "aura/user/user/interaction_impl.h"
#include "acme/constant/timer.h"
#include "acme/constant/user_key.h"
#include "acme/constant/windowing2.h"
#include "aura/platform/message_queue.h"
#include "aura_posix/node.h"
#include "aura/graphics/image/context.h"
#include "aura/graphics/image/drawing.h"
#include "aura/platform/application.h"
#include "acme/operating_system/a_system_menu.h"
#include "acme_windowing_g/gtk_3_and_4.h"
#include "acme_windowing_g/activation_token.h"
//#include "acme/operating_system/x11/display_lock.h"


//void on_sn_launch_context(void * pSnContext, Window window);

void on_sn_launch_complete(void* pSnContext);
#ifndef MORE_LOG
#define MORE_LOG 0
#endif

::particle* user_synchronization();


#undef ALOG_CONTEXT
#define ALOG_CONTEXT ::trace_object(::trace_category_windowing)

//#include "../node_gtk/gtk_3_and_4.cpp"


namespace windowing_gtk3
{


   // // Callback for focus-in event
   // static gboolean on_drawing_area_focus_in(GtkWidget *widget, GdkEventFocus *event, gpointer p) {
   //    g_print("Drawing area has gained focus.\n");
   //    auto * pwindow = (::windowing_gtk3::window*) p;
   //    if (pwindow->_on_focus_in(widget, event))
   //    {
   //
   //       return TRUE;
   //    }
   //    return FALSE;  // Return FALSE to allow default handling (e.g., focus visual appearance)
   // }
   //
   // // Callback for focus-out event
   // static gboolean on_drawing_area_on_focus(GtkWidget *widget, GdkEventFocus *event, gpointer p) {
   //    g_print("Drawing area has lost focus.\n");
   //    auto * pwindow = (::windowing_gtk3::window*) p;
   //    if (pwindow->_on_drawing_area_focus_out(widget, event))
   //    {
   //
   //       return TRUE;
   //
   //    }
   //    return FALSE;  // Return FALSE to allow default handling
   // }

   // Callback when the preedit string changes
   static void on_preedit_changed(GtkWidget* widget, GdkEventKey* event, gpointer p)
   {
      try
      {
         auto* pwindow = (::windowing_gtk3::window *)p;
         pwindow->_on_preedit_changed();
         g_print("Pre-edit changed:\n");
      }
      catch (const ::exception & e)
      {
         try { ::errorf("Unhandled ::exception in on_preedit_changed: %s", e.get_message().c_str()); } catch (...) {}
      }
      catch (...)
      {
         try { ::errorf("Unhandled unknown exception in on_preedit_changed"); } catch (...) {}
      }
   }


   // Callback when the commit event occurs
   static void on_commit(GtkWidget* widget, gchar* text, gpointer p)
   {
      try
      {
         auto* pwindow = (::windowing_gtk3::window *)p;
         pwindow->_on_text((const_char_pointer )text);
         g_print("Committed text: %s\n", text);
      }
      catch (const ::exception & e)
      {
         try { ::errorf("Unhandled ::exception in on_commit: %s", e.get_message().c_str()); } catch (...) {}
      }
      catch (...)
      {
         try { ::errorf("Unhandled unknown exception in on_commit"); } catch (...) {}
      }
   }


   // Callback when the preedit starts
   static void on_preedit_start(GtkWidget* widget, gpointer p)
   {
      auto* pwindow = (::windowing_gtk3::window *)p;
      g_print("Pre-edit started\n");
   }


   // Callback when the preedit ends
   static void on_preedit_end(GtkWidget* widget, gpointer p)
   {
      auto* pwindow = (::windowing_gtk3::window *)p;
      g_print("Pre-edit ended\n");
   }


   window::window()
   {

      //m_bXShmPutImagePending = false;
      //m_bXShmComplete = false;
      //m_pWindow4 = this;

      //m_bNetWmStateHidden = false;
      //m_bNetWmStateMaximized = false;
      //m_bNetWmStateFocused = false;

      //      for (auto & i : m_iaNetWmState)
      //      {
      //
      //         i = -1;
      //
      //      }

      //m_cursorLast = 0;

      m_bImFocus = false;

      m_pimcontext = nullptr;

      m_pgtkwidgetSystemMenu = nullptr;

      //      m_htask = 0;

      //m_window = None;

      //m_pwindow = nullptr;

      //m_bMessageOnlyWindow = false;

      //zero(m_visual);

      //m_iDepth = -1;

      //m_iScreen = -1;

      //m_colormap = None;

      //m_iXic = 0;

   }


   window::~window()
   {

   }


   void window::on_initialize_particle()
   {

      ::windowing_posix::window::on_initialize_particle();
      ::gtk3::acme::windowing::window::on_initialize_particle();

   }


   // void window::_set_oswindow(::::acme::windowing::window * pacmewindowingwindow)
   // {
   //
   //
   // }
   //
   //
   // ::oswindow window::oswindow() const
   // {
   //
   //    return (::oswindow)this;
   // }
   //

   // Callback to handle button-press-happening for menu item
   gboolean on_menu_item_button_press(GtkWidget* widget, GdkEventButton* happening, gpointer p)
   {
      try
      {
         if (happening->button == 1)
         {
            // Left mouse button
            auto* pitem = (::operating_system::a_system_menu_item *)p;

            auto pwindow = (::windowing_gtk3::window *)pitem->m_pWindowingImplWindow;
            gtk_widget_hide(GTK_WIDGET(pwindow->m_pgtkwidgetSystemMenu));

            gtk_menu_popdown(GTK_MENU(pwindow->m_pgtkwidgetSystemMenu));

            gtk_widget_destroy(pwindow->m_pgtkwidgetSystemMenu);
            pwindow->_on_a_system_menu_item_button_press(pitem, widget, happening);

            pwindow->m_psystemmenu.release();

            pwindow->m_pgtkwidgetSystemMenu = nullptr;
         }
         else if (happening->button == 3)
         {
            // Right mouse button
         }
      }
      catch (const ::exception & e)
      {
         try { ::errorf("Unhandled ::exception in on_menu_item_button_press: %s", e.get_message().c_str()); } catch (...) {}
      }
      catch (...)
      {
         try { ::errorf("Unhandled unknown exception in on_menu_item_button_press"); } catch (...) {}
      }
      return FALSE; // Return FALSE to propagate the happening, or TRUE to stop further happening handling
   }


   // Callback for when menu items are activated
   void on_menu_item_clicked(GtkMenuItem* menuitem, gpointer p)
   {
      try
      {

         auto* pitem = (::operating_system::a_system_menu_item *)p;

         auto pwindow = (::windowing_gtk3::window *)pitem->m_pWindowingImplWindow;

         gtk_widget_hide(GTK_WIDGET(pwindow->m_pgtkwidgetSystemMenu));

         gtk_menu_popdown(GTK_MENU(pwindow->m_pgtkwidgetSystemMenu));

         gtk_widget_destroy(pwindow->m_pgtkwidgetSystemMenu);

         pwindow->m_pgtkwidgetSystemMenu = nullptr;

         pwindow->on_a_system_menu_item(pitem, nullptr);

         pwindow->m_psystemmenu.release();

      }
      catch (const ::exception & e)
      {
         try { ::errorf("Unhandled ::exception in on_menu_item_clicked: %s", e.get_message().c_str()); } catch (...) {}
      }
      catch (...)
      {
         try { ::errorf("Unhandled unknown exception in on_menu_item_clicked"); } catch (...) {}
      }

   }


   void window::_on_a_system_menu_item_button_press(::operating_system::a_system_menu_item* pitem, GtkWidget* pwidget,
                                                    GdkEventButton* peventbutton)
   {

      if (pitem->m_strAtom == "***move")
      {

         gtk_window_begin_move_drag(
            GTK_WINDOW(m_pgtkwidget),
            peventbutton->button,
            peventbutton->x_root,
            peventbutton->y_root,
            peventbutton->time);

      }
      else if (pitem->m_strAtom == "***size")
      {

         gtk_window_begin_resize_drag(
            GTK_WINDOW(m_pgtkwidget),
            GDK_WINDOW_EDGE_SOUTH_EAST,
            peventbutton->button,
            peventbutton->x_root,
            peventbutton->y_root,
            peventbutton->time);

      }

   }


   void window::defer_show_system_menu(::user::mouse* pmouse)
   {

      //node()->defer_show_system_menu(pmouse);

      m_psystemmenu = m_pacmeuserinteraction->create_system_menu();

      GtkWidget* menu_item;

      if (m_pgtkwidgetSystemMenu)
      {

         gtk_widget_hide(GTK_WIDGET(m_pgtkwidgetSystemMenu));

         gtk_menu_popdown(GTK_MENU(m_pgtkwidgetSystemMenu));

         gtk_widget_destroy(m_pgtkwidgetSystemMenu);

      }

      m_pgtkwidgetSystemMenu = gtk_menu_new();

      for (auto& pitem: *m_psystemmenu)
      {
         ::string strAtom = pitem->m_strAtom;
         if (pitem->m_strName.is_empty())
         {
            menu_item = gtk_separator_menu_item_new();
         }
         else
         {
            menu_item = gtk_menu_item_new_with_label(pitem->m_strName);
            pitem->m_pWindowingImplWindow = this;
            if (pitem->m_strAtom.begins("***"))
            {
               gtk_widget_add_events(menu_item, GDK_BUTTON_PRESS_MASK);

               // Connect the button-press-happening signal to handle button press happenings on menu items
               g_signal_connect(menu_item, "button-press-happening", G_CALLBACK(on_menu_item_button_press), pitem.m_p);

            }
            else
            {
               g_signal_connect(menu_item, "activate", G_CALLBACK(on_menu_item_clicked), pitem.m_p);
            }
         }
         gtk_menu_shell_append(GTK_MENU_SHELL(m_pgtkwidgetSystemMenu), menu_item);
         ///gtk_widget_show(menu_item);
      }

      // Add menu items
      //      menu_item2 = gtk_menu_item_new_with_label("Option 2");
      //      menu_item3 = gtk_menu_item_new_with_label("Quit");

      // Connect signals for menu items
      //      g_signal_connect(menu_item2, "activate", G_CALLBACK(on_menu_item_clicked), this);
      //      g_signal_connect(menu_item3, "activate", G_CALLBACK(gtk_main_quit), NULL); // Exit on quit

      // Add the items to the menu
      //      gtk_menu_shell_append(GTK_MENU_SHELL(menu), menu_item2);
      //      gtk_menu_shell_append(GTK_MENU_SHELL(menu), menu_item3);

      // Show the items
      gtk_widget_show_all(m_pgtkwidgetSystemMenu);

      auto* pevent = (GdkEvent *)pmouse->m_pOsMouseDataOkIfOnStack;

      gtk_menu_popup_at_pointer(GTK_MENU(m_pgtkwidgetSystemMenu), (GdkEvent *)pevent);
      // Show the menu at the pointer location


   }


   void window::main_send(const ::procedure& procedure)
   {

      auto pwindowing = system()->windowing();

      if (!pwindowing)
      {

         return;

      }

      pwindowing->main_send(procedure);

   }


   void window::main_post(const ::procedure& procedure)
   {

      auto pwindowing = system()->windowing();

      if (!pwindowing)
      {

         return;

      }

      pwindowing->main_post(procedure);

   }


   //   // Callback function to draw on the drawing area
   //   static gboolean on_draw_event(GtkWidget *widget, cairo_t *cr, gpointer p)
   //   {
   //      auto pwindow = (::windowing_gtk3::window*) p;
   //      pwindow->_on_cairo_draw(widget, cr);
   //      return FALSE;
   //   }
   //


   //   void GtkDrawingAreaDrawFunc (
   //  GtkDrawingArea* drawing_area,
   //  cairo_t* cr,
   //  int width,
   //  int height,
   //  gpointer p
   //)
   //   {
   //      auto pwindow = (::windowing_gtk3::window*) p;
   //pwindow->_on_cairo_draw(GTK_WIDGET(drawing_area), cr);
   //
   //   }


   void window::request_initial_frame(const char *reason)
   {
      if (m_bRequestedInitialFrame || !user_interaction()) return;
      m_bRequestedInitialFrame = true;
      information() << "GTK3: requesting initial frame: " << reason
         << " for " << ::platform::type(user_interaction()).name();
      user_interaction()->set_need_layout();
      user_interaction()->set_need_redraw();
      user_interaction()->post_redraw();
   }

   void window::_on_cairo_draw(GtkWidget* widget, cairo_t* cr)
   {

      // Micro dialogs use Nano graphics, not Aura's graphics-thread buffer.
      if (m_pacmeuserinteraction && !user_interaction())
      {
         ::gtk3::acme::windowing::window::_on_cairo_draw(widget, cr);
         return;
      }

#if MORE_LOG
      fprintf(
   stderr,
   "ACTIVE GTK3 DRAW: %s:%d widget=%p cr=%p\n",
   __FILE__,
   __LINE__,
   static_cast<void *>(widget),
   static_cast<void *>(cr));

      fflush(stderr);
#endif

      try
      {

         auto pbuffer = m_pgraphicsgraphics;

         if (!pbuffer)
         {
            request_initial_frame("graphics buffer not ready");
            return;

         }

         synchronous_lock slGraphics(pbuffer->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

         auto pitem = pbuffer->get_screen_item();

         if (!pitem)
         {
            slGraphics.unlock();
            request_initial_frame("screen buffer item not ready");
            return;

         }

         synchronous_lock slImage(pitem->m_pmutex, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
         if (!pitem->m_pimageBufferItem || !pitem->m_pimageBufferItem.ok())
         {
            slImage.unlock();
            slGraphics.unlock();
            request_initial_frame("screen image not ready");
            return;
         }

         if (pitem && pitem->m_pimageBufferItem && pitem->m_pimageBufferItem.ok())
         {

            const auto sizeImage = pitem->m_pimageBufferItem->size();
            if (!m_bLoggedInitialFrame)
            {
               m_bLoggedInitialFrame = true;
               information() << "GTK3: presenting initial frame for "
                  << ::platform::type(user_interaction()).name()
                  << " source=" << sizeImage.cx << "x" << sizeImage.cy
                  << " origin=" << pitem->m_pimageBufferItem->m_point.x << ","
                  << pitem->m_pimageBufferItem->m_point.y
                  << " widget=" << gtk_widget_get_allocated_width(widget) << "x"
                  << gtk_widget_get_allocated_height(widget);
            }
#if MORE_LOG
            const int iGtkWidth = gtk_widget_get_allocated_width(widget);

            const int iGtkHeight = gtk_widget_get_allocated_height(widget);

            const int iGtkScale = gtk_widget_get_scale_factor(widget);

            cairo_matrix_t matrix;

            cairo_get_matrix(cr, &matrix);

            fprintf(
               stderr,
               "GTK3 PRESENT: "
               "gtk-allocation=%dx%d "
               "gtk-scale=%d "
               "m_pointWindow=%dx%d "
               "m_sizeWindow=%dx%d "
               "image=%dx%d "
               "CTM=[%.2f %.2f %.2f %.2f %.2f %.2f]\n",
               iGtkWidth,
               iGtkHeight,
               iGtkScale,
               m_pointWindow.x,
               m_pointWindow.y,
               m_sizeWindow.cx,
               m_sizeWindow.cy,
               sizeImage.cx,
               sizeImage.cy,
               matrix.xx,
               matrix.yx,
               matrix.xy,
               matrix.yy,
               matrix.x0,
               matrix.y0);

            fflush(stderr);
#endif

            auto pdraw2dgraphics = createø<::draw2d::graphics>();
            //         cairo_set_source_rgba(cr, 0, 0, 0, 0); // Fully transparent background
            //         cairo_set_operator(cr, CAIRO_OPERATOR_CLEAR);
            //         cairo_paint(cr);
            //
            //         cairo_set_source_rgba(cr, 0, 0, 0, 0.5); // Fully transparent background
            //         cairo_set_operator(cr, CAIRO_OPERATOR_SOURCE);
            //         cairo_paint(cr);
            //
            //          cairo_set_source_rgba(cr, 0.1, 0.5, 0.8, 0.7);
            //         //
            //         // // Draw rectangle
            //          cairo_rectangle(cr, 50, 50, 200, 100); // x, y, width, height
            //          cairo_fill(cr);
            //
            //         return;

            //auto pdraw2dgraphics = createø<::draw2d::graphics>();

            pdraw2dgraphics->attach(cr);
            //pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_set);
            ::f64_rectangle rectangleSource;
            //int width = gtk_widget_get_allocated_width(widget);
            //int height = gtk_widget_get_allocated_height(widget);
            // Copy the viewport belonging to this buffered frame, which may
            // precede the current window position during a move.
            int x = pitem->m_pimageBufferItem->m_point.x;
            int y = pitem->m_pimageBufferItem->m_point.y;
            int width = sizeImage.cx;
            int height = sizeImage.cy;
#if MORE_LOG
            information() << "GTK3 present: buffered source origin=" << x << "," << y
               << " size=" << width << "," << height
               << " current window origin=" << m_pointWindow.x << "," << m_pointWindow.y;
#endif
            rectangleSource.left = x;
            rectangleSource.top = y;
            rectangleSource.set_size({width,height});
            ::f64_rectangle rectangleTarget;
            int xTarget = 0;
            int yTarget = 0;
            int widthTarget = m_sizeWindow.cx;
            int heightTarget = m_sizeWindow.cy;
            rectangleTarget.left = xTarget;
            rectangleTarget.top = yTarget;
            rectangleTarget.set_size({widthTarget, heightTarget});
            ///pdraw2dgraphics->fill_solid_rectangle(r, argb(0, 0, 0, 0));
            pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_set);
            ::image::image_source imagesource(pitem->m_pimageBufferItem, rectangleSource);
            ::image::image_drawing_options imagedrawingoptions(rectangleTarget);
            ::image::image_drawing imagedrawing(imagedrawingoptions, imagesource);
            pdraw2dgraphics->draw(imagedrawing);
            
            if(1)
            {
                
                pdraw2dgraphics->set_alpha_mode(::draw2d::e_alpha_mode_blend);
                auto rectangleDiagnostic1 = ::f64_rectangle_dimension(0, 0, 50, 50);
                auto colorDiagnostic1 = ::argb(0.5, 0.2, 0.6, 0.9);
                pdraw2dgraphics->fill_solid_rectangle(rectangleDiagnostic1, colorDiagnostic1);
                auto rectangleDiagnostic2 = ::f64_rectangle_dimension(m_sizeWindow.cx - 50, 0, 50, 50);
                auto colorDiagnostic2 = ::argb(0.5, 0.2, 0.6, 0.9);
                pdraw2dgraphics->fill_solid_rectangle(rectangleDiagnostic2, colorDiagnostic2);
                auto rectangleDiagnostic3 = ::f64_rectangle_dimension(0, m_sizeWindow.cy - 50, 50, 50);
                auto colorDiagnostic3 = ::argb(0.5, 0.2, 0.6, 0.9);
                pdraw2dgraphics->fill_solid_rectangle(rectangleDiagnostic3, colorDiagnostic3);
                auto rectangleDiagnostic4 = ::f64_rectangle_dimension(m_sizeWindow.cx - 50, m_sizeWindow.cy - 50, 50, 50);
                auto colorDiagnostic4 = ::argb(0.5, 0.2, 0.6, 0.9);
                pdraw2dgraphics->fill_solid_rectangle(rectangleDiagnostic4, colorDiagnostic4);
                
            }
            
            pdraw2dgraphics->detach();

            pbuffer->on_end_draw();

         }
         
         
        //~ cairo_set_source_rgba(cr, 0.1, 0.5, 0.8, 0.7);
        //~ //         //
        //~ //         // // Draw rectangle
        //~ cairo_rectangle(cr, 0, 0, 50, 50); // x, y, width, height
        //~ cairo_fill(cr);


         // ::f64_rectangle r;
         //
         // r.left = 10;
         // r.top = 10;
         // r.right = 80;
         // r.bottom = 80;
         //
         // pdraw2dgraphics->fill_solid_rectangle(r, argb(1.0,0.1, 0.5, 0.8 ));


         // cairo_set_source_rgba(cr, 0, 0, 0, 0); // Fully transparent background
         // cairo_set_operator(cr, CAIRO_OPERATOR_SOURCE);
         // cairo_paint(cr);
         // // Set color for drawing (RGB)
         // cairo_set_source_rgb(cr, 0.1, 0.5, 0.8);
         //
         // // Draw rectangle
         // cairo_rectangle(cr, 50, 50, 200, 100); // x, y, width, height
         // cairo_fill(cr);
         //
         // // Set color for ellipse
         // cairo_set_source_rgb(cr, 0.8, 0.1, 0.5);
         //
         // // Draw ellipse
         // cairo_save(cr);
         // cairo_translate(cr, 150, 250); // Move to center of the ellipse
         // cairo_scale(cr, 1.5, 1.0);     // Scale to make an ellipse
         // cairo_arc(cr, 0, 0, 50, 0, 2 * G_PI); // Draw a circle, but scaled
         // cairo_restore(cr);
         //
         // cairo_fill(cr);

         //return FALSE;
      }
      catch (...)
      {

         error() << "window::_on_cairo_draw let me guess, nothing or something is not being drawn?! exception";

      }

   }


   //   ::pointer < ::operating_system::a_system_menu > window::create_system_menu()
   //   {
   //
   //      auto psystemmenu = allocateø ::operating_system::a_system_menu();
   //
   //      psystemmenu->add_item("Minimize", "minimize");
   //      psystemmenu->add_item("Maximize", "maximize");
   //      psystemmenu->add_item("Drag to Move","***move");
   //      psystemmenu->add_item("Drag to Size", "***size");
   //      psystemmenu->add_separator();
   //      psystemmenu->add_item("About...", "about_box");
   //      psystemmenu->add_separator();
   //      psystemmenu->add_item("Close", "close");
   //
   //      return psystemmenu;
   //
   //   }





   //// Define custom regions for resizing
   //enum {
   //    RESIZE_NONE = 0,
   //    RESIZE_TOP = 1 << 0,
   //    RESIZE_BOTTOM = 1 << 1,
   //    RESIZE_LEFT = 1 << 2,
   //    RESIZE_RIGHT = 1 << 3
   //};
   //
   //// Detect which edge is being resized
   //static int detect_resize_edge(GtkWidget *window, int x, int y) {
   //    int edge = RESIZE_NONE;
   //
   //    int width = gtk_widget_get_allocated_width(window);
   //    int height = gtk_widget_get_allocated_height(window);
   //
   //    // Allow resizing near the window borders (e.g., 10px near the edges)
   //    int border = 10;
   //
   //    if (x < border)
   //        edge |= RESIZE_LEFT;
   //    if (x > width - border)
   //        edge |= RESIZE_RIGHT;
   //    if (y < border)
   //        edge |= RESIZE_TOP;
   //    if (y > height - border)
   //        edge |= RESIZE_BOTTOM;
   //
   //    return edge;
   //}


   bool window::_on_button_press(GtkWidget* widget, GdkEventButton* happening)
   {

      //   if (happening->button == GDK_BUTTON_PRIMARY) {
      //      resize_edge = detect_resize_edge(widget, happening->x, happening->y);
      //
      //      if (resize_edge != RESIZE_NONE) {
      //         resizing = TRUE;
      //         start_x = happening->x_root;
      //         start_y = happening->y_root;
      //
      //         // Store initial window dimensions
      //         gtk_window_get_size(GTK_WINDOW(widget), &start_width, &start_height);
      //         return true;
      //      }
      //   }
      //auto pwindow = m_pwindow;

      //if(::is_set(pwindow))
      {

         auto pmouse = create_newø<::message::mouse>();

         pmouse->m_operatingsystemwindow = this->operating_system_window();

         pmouse->m_pOsMouseDataOkIfOnStack = happening;

         pmouse->m_pwindow = this;

         if (happening->button == GDK_BUTTON_PRIMARY)
         {
            pmouse->m_eusermessage = ::user::e_message_left_button_down;
         }
         else if (happening->button == GDK_BUTTON_SECONDARY)
         {
            pmouse->m_eusermessage = ::user::e_message_right_button_down;
         }
         else if (happening->button == GDK_BUTTON_MIDDLE)
         {
            pmouse->m_eusermessage = ::user::e_message_middle_button_down;
         }

         m_pointCursor2.x = happening->x;

         m_pointCursor2.y = happening->y;

         pmouse->m_pointHost.x = happening->x;

         pmouse->m_pointHost.y = happening->y;

         pmouse->m_pointAbsolute.x = happening->x_root;

         pmouse->m_pointAbsolute.y = happening->y_root;

         //pmouse->m_time.m_iSecond = millis / 1_k;

         //pmouse->m_time.m_iNanosecond = (millis % 1_k) * 1_M;

         //pwindow->message_handler(pmouse);

         //wayland_windowing()->post_ui_message(pmouse);

         this->message_handler(pmouse);

      }

      return true;

   }


   bool window::_on_button_release(GtkWidget* widget, GdkEventButton* happening)
   {
      //   if (happening->button == GDK_BUTTON_PRIMARY && resizing) {
      //      resizing = FALSE;
      //      return true;
      //   }
      //

      //auto pwindow = m_pwindow;

      //if(::is_set(pwindow))
      {

         auto pmouse = create_newø<::message::mouse>();

         pmouse->m_operatingsystemwindow = this->operating_system_window();

         pmouse->m_pwindow = this;

         if (happening->button == GDK_BUTTON_PRIMARY)
         {

            pmouse->m_eusermessage = ::user::e_message_left_button_up;

         }
         else if (happening->button == GDK_BUTTON_SECONDARY)
         {

            pmouse->m_eusermessage = ::user::e_message_right_button_up;

         }
         else if (happening->button == GDK_BUTTON_MIDDLE)
         {

            pmouse->m_eusermessage = ::user::e_message_middle_button_up;

         }

         m_pointCursor2.x = happening->x;

         m_pointCursor2.y = happening->y;

         pmouse->m_pointHost.x = happening->x;

         pmouse->m_pointHost.y = happening->y;

         pmouse->m_pointAbsolute.x = happening->x_root;

         pmouse->m_pointAbsolute.y = happening->y_root;

         //pmouse->m_time.m_iSecond = millis / 1_k;

         //pmouse->m_time.m_iNanosecond = (millis % 1_k) * 1_M;

         //pwindow->message_handler(pmouse);

         //wayland_windowing()->post_ui_message(pmouse);

         this->message_handler(pmouse);

      }

      return true;

   }


   bool window::_on_motion_notify(GtkWidget* widget, GdkEventMotion* happening)
   {


      //    if (resizing) {
      //        int dx = happening->x_root - start_x;
      //        int dy = happening->y_root - start_y;
      //
      //        int new_width = start_width;
      //        int new_height = start_height;
      //
      //        // Adjust width/height based on the direction of resize
      //        if (resize_edge & RESIZE_RIGHT)
      //            new_width += dx;
      //        if (resize_edge & RESIZE_LEFT) {
      //            new_width -= dx;
      //            gtk_window_move(GTK_WINDOW(widget), happening->x_root, happening->y_root); // Move window if resizing from the left
      //        }
      //        if (resize_edge & RESIZE_BOTTOM)
      //            new_height += dy;
      //        if (resize_edge & RESIZE_TOP) {
      //            new_height -= dy;
      //            gtk_window_move(GTK_WINDOW(widget), happening->x_root, happening->y_root); // Move window if resizing from the top
      //        }
      //
      //        // Set minimum window size
      //        new_width = MAX(new_width, 100);
      //        new_height = MAX(new_height, 100);
      //
      //        // Apply the ___new size
      //        gtk_window_resize(GTK_WINDOW(widget), new_width, new_height);
      //        return true;
      //    }

      //auto pwindow = m_pwindow;

      //if(::is_set(pwindow))
      {

         auto pmouse = create_newø<::message::mouse>();

         pmouse->m_operatingsystemwindow = this->operating_system_window();

         pmouse->m_pwindow = this;

         pmouse->m_eusermessage = ::user::e_message_mouse_move;

         m_pointCursor2.x = happening->x;

         m_pointCursor2.y = happening->y;

         pmouse->m_pointHost.x = happening->x;

         pmouse->m_pointHost.y = happening->y;

         pmouse->m_pointAbsolute.x = happening->x_root;

         pmouse->m_pointAbsolute.y = happening->y_root;

         //pmouse->m_time.m_iSecond = millis / 1_k;

         //pmouse->m_time.m_iNanosecond = (millis % 1_k) * 1_M;

         //pwindow->message_handler(pmouse);

         //wayland_windowing()->post_ui_message(pmouse);

         this->message_handler(pmouse);

      }

      return false;

   }


   bool window::_on_enter_notify(GtkWidget* widget, GdkEventCrossing* happening)
   {

      //   {
      //      int edge = detect_resize_edge(widget, happening->x, happening->y);
      //
      //      GdkWindow *gdk_window = gtk_widget_get_window(widget);
      //      GdkDisplay *display = gdk_window_get_display(gdk_window);
      //
      //      GdkCursor *cursor = NULL;
      //      if (edge & RESIZE_LEFT || edge & RESIZE_RIGHT)
      //         cursor = gdk_cursor_new_for_display(display, GDK_SB_H_DOUBLE_ARROW);
      //      else if (edge & RESIZE_TOP || edge & RESIZE_BOTTOM)
      //         cursor = gdk_cursor_new_for_display(display, GDK_SB_V_DOUBLE_ARROW);
      //
      //      gdk_window_set_cursor(gdk_window, cursor);
      //      if (cursor)
      //         g_object_unref(cursor);
      //   }

      return TRUE;


   }


   bool window::_on_window_state(GtkWidget* widget, GdkEventWindowState* happening)
   {

      if (m_pacmeuserinteraction && !user_interaction())
      {
         return ::gtk3::acme::windowing::window::_on_window_state(widget, happening);
      }

      if (happening->changed_mask & GDK_WINDOW_STATE_FOCUSED)
      {

         ::cast<::user::interaction> puserinteraction = m_pacmeuserinteraction;

         if (happening->new_window_state & GDK_WINDOW_STATE_FOCUSED)
         {

            m_bHasFocusCached = true;

            ///            puserinteraction->display(::e_display_normal);

            //         puserinteraction->set_need_layout();

         }
         else
         {

            m_bHasFocusCached = false;

         }

         if (puserinteraction)
         {

            puserinteraction->set_need_redraw();

            puserinteraction->post_redraw();

         }
         else
         {

            redraw_window(nullptr, nullptr, 0);

         }


      }

      if (happening->changed_mask & GDK_WINDOW_STATE_MAXIMIZED)
      {

         ::cast<::user::interaction> puserinteraction = m_pacmeuserinteraction;

         auto pgdkwindow = gtk_widget_get_window(m_pgtkwidget);

         auto state = gdk_window_get_state(pgdkwindow);

         //if(happening->new_window_state & GDK_WINDOW_STATE_MAXIMIZED)
         if (state & GDK_WINDOW_STATE_MAXIMIZED)
         {

            puserinteraction->layout().m_statea[::user::e_layout_window].m_edisplay = e_display_zoomed;

            if (puserinteraction->layout().m_statea[::user::e_layout_sketch].m_edisplay
                != e_display_zoomed)
            {

               puserinteraction->display_zoomed();

               puserinteraction->set_reposition(true);

               puserinteraction->set_need_layout();

               puserinteraction->set_need_redraw();

               puserinteraction->post_redraw();

            }

         }
         else
         {

            if (puserinteraction->layout().m_statea[::user::e_layout_sketch].m_edisplay
                == e_display_zoomed)
            {

               puserinteraction->display_previous_restore();

               puserinteraction->set_reposition(true);

               puserinteraction->set_need_layout();

               puserinteraction->set_need_redraw();

               puserinteraction->post_redraw();

            }


         }

      }

      if (happening->changed_mask & GDK_WINDOW_STATE_ICONIFIED)
      {

         if (happening->new_window_state & GDK_WINDOW_STATE_ICONIFIED)
         {

            ::cast<::user::interaction> puserinteraction = m_pacmeuserinteraction;

            puserinteraction->layout().m_statea[::user::e_layout_window].m_edisplay = e_display_iconic;

         }
         else
         {

            ::cast<::user::interaction> puserinteraction = m_pacmeuserinteraction;

            //puserinteraction->display(::e_display_normal);

            puserinteraction->on_display_restore(nullptr);

            // puserinteraction->set_need_layout();
            //
            // puserinteraction->set_need_redraw();
            //
            // puserinteraction->post_redraw();

         }

      }

      return false;

   }


   bool window::_on_focus_in(GtkWidget* widget, GdkEventFocus* event)
   {

      if (::gtk3::acme::windowing::window::_on_focus_in(widget, event))
      {

         return true;

      }

      if (!m_bImFocus)
      {

         //gtk_widget_set_im_context(m_pdrawingarea, m_pimcontext);

         gtk_im_context_focus_in(m_pimcontext);

         m_bImFocus = true;


      }

      return false;
   }


   bool window::_on_focus_out(GtkWidget* widget, GdkEventFocus* event)
   {
      if (::gtk3::acme::windowing::window::_on_focus_out(widget, event))
      {

         return true;

      }
      if (m_bImFocus)
      {

         gtk_im_context_focus_out(m_pimcontext);

         //gtk_widget_set_im_context(m_pdrawingarea, m_pimcontext);

         m_bImFocus = false;

      }

      return false;
   }


   bool window::_on_key_press(GtkWidget* widget, GdkEventKey* event)
   {
      if (::gtk3::acme::windowing::window::_on_key_press(widget, event))
      {

         return true;

      }
      _on_gtk_key_pressed(event->keyval, event->hardware_keycode);
      // GtkIMContext *im_context = gtk_widget_get_im_context(widget);
      //
      // // Pass the key press event to the IM context
      bool bHandled = (gtk_im_context_filter_keypress(m_pimcontext, event));

#if defined(__SUNOS__)
      // Some OpenIndiana IM configurations leave ordinary printable keys
      // unhandled. Key-down messages alone do not carry character text.
      if (!bHandled && !(event->state & (GDK_CONTROL_MASK | GDK_MOD1_MASK | GDK_SUPER_MASK | GDK_META_MASK)))
      {

         auto unicode = gdk_keyval_to_unicode(event->keyval);
         if (unicode && g_unichar_isprint(unicode))
         {

            gchar text[7] = {};
            auto length = g_unichar_to_utf8(unicode, text);
            text[length] = '\0';
            information() << "GTK3 key: IM unhandled, delivering printable text";
            _on_text(text);
            bHandled = true;

         }

      }
#endif

      gchar* preedit_string = NULL;

      gint cursor_pos = 0;

      gtk_im_context_get_preedit_string(m_pimcontext, &preedit_string, NULL, &cursor_pos);

      if (preedit_string)
      {

         g_print("Intermediate preedit text at key pressed: %s\n", preedit_string);

         ::string str(preedit_string);

         if (str.has_character())
         {

            _on_text(str);

         }
         g_free(preedit_string);
      }
      return bHandled;

   }


   bool window::_on_key_release(GtkWidget* widget, GdkEventKey* event)
   {

      if (::gtk3::acme::windowing::window::_on_key_release(widget, event))
      {

         return true;

      }

      _on_gtk_key_released(event->keyval, event->hardware_keycode);
      // GtkIMContext *im_context = gtk_widget_get_im_context(widget);
      //
      // // Pass the key press event to the IM context
      bool bHandled = gtk_im_context_filter_keypress(m_pimcontext, event);
      // Event was consumed by the IM context, return TRUE to stop further processing
      gchar* preedit_string = NULL;

      gint cursor_pos = 0;

      gtk_im_context_get_preedit_string(m_pimcontext, &preedit_string, NULL, &cursor_pos);

      if (preedit_string)
      {

         g_print("Intermediate preedit text at key released: %s\n", preedit_string);

         ::string str(preedit_string);

         if (str.has_character())
         {

            _on_text(str);

         }
         g_free(preedit_string);
      }

      return bHandled;

   }


   void window::_on_gtk_key_pressed(::u64 uGtkKey, ::u64 uGtkKeyCode)
   {

      auto ekey = gtk_key_as_user_ekey(uGtkKey);

      if (ekey != ::user::e_key_none)
      {

         auto pkey = create_newø<::message::key>();

         pkey->m_eusermessage = ::user::e_message_key_down;

         pkey->m_operatingsystemwindow = this->operating_system_window();

         pkey->m_pwindow = this;

         pkey->m_ekey = ekey;

         ::cast<::user::interaction> puserinteraction = m_pacmeuserinteraction;

         if (!puserinteraction) return;
         // GTK must return to its main loop: key handlers can request clipboard
         // data or show native windows, both of which need that same loop.
         puserinteraction->user_post([puserinteraction, pkey]()
         {
            puserinteraction->message_handler(pkey);
         });

         //         message_handler(pkey);

         //         aaa_m_pacmeuserinteractionKeyboardFocus->send_message(pkey);

      }

   }


   void window::_on_gtk_key_released(::u64 uGtkKey, ::u64 uGtkKeyCode)
   {

      auto ekey = gtk_key_as_user_ekey(uGtkKey);

      if (ekey != ::user::e_key_none)
      {

         auto pkey = create_newø<::message::key>();

         pkey->m_eusermessage = ::user::e_message_key_up;

         pkey->m_operatingsystemwindow = this->operating_system_window();

         pkey->m_pwindow = this;

         pkey->m_ekey = ekey;

         ::cast<::user::interaction> puserinteraction = m_pacmeuserinteraction;

         if (!puserinteraction) return;
         // GTK must return to its main loop: key handlers can request clipboard
         // data or show native windows, both of which need that same loop.
         puserinteraction->user_post([puserinteraction, pkey]()
         {
            puserinteraction->message_handler(pkey);
         });

         //aaa_m_pacmeuserinteractionKeyboardFocus->send_message(pkey);

      }

   }


   bool window::_on_gtk_scroll(GtkWidget * pwidget, GdkEventScroll * pscroll)
   {

      auto pmouse = create_newø<::message::mouse_wheel>();

      pmouse->m_operatingsystemwindow = this->operating_system_window();

      pmouse->m_pwindow = this;

      // GdkEventSequence * sequence = gtk_gesture_get_last_updated_sequence(GTK_GESTURE(pgesture));
      //
      // // Get the GdkEvent from the sequence
      // GdkEvent * happening = gtk_gesture_get_last_event(GTK_GESTURE(pgesture), sequence);
      //
      // guint32 timestamp = gdk_event_get_time(happening);
      //
      // pmouse->m_iTimestamp = timestamp;

      pmouse->m_eusermessage = ::user::e_message_mouse_wheel;

      informationf("_on_gtk_scroll(%0.2f, %0.2f)", pscroll->delta_x, pscroll->delta_y);


            ::i32_point pointHost(pscroll->x, pscroll->y);

            pmouse->m_pointHost = pointHost;

            //            _defer_translate_to_absolute_coordinates_unlocked(pointCursor);

            ///::i32_point pointCursor(pscroll->x_root, pscroll->y_root);

         m_pointCursor2.x = pscroll->x;

         m_pointCursor2.y = pscroll->y;

         pmouse->m_pointHost.x = pscroll->x;

         pmouse->m_pointHost.y = pscroll->y;

         pmouse->m_pointAbsolute.x = pscroll->x_root;

         pmouse->m_pointAbsolute.y = pscroll->y_root;

            debugf("Scroll event: dx=%d, dy=%d, cursor position: x=%df, y=%d at host: x=%df, y=%d\n",
               pscroll->delta_x,
               pscroll->delta_y,
               pscroll->x_root,
               pscroll->y_root,
               pscroll->x,
               pscroll->y);

      //    }
      //    else
      //    {
      //
      //       debugf("Failed to get cursorpos. Use last recorded position x=%d, y=%d", m_pointCursor2.x, m_pointCursor2.y);
      //
      //       pmouse->m_pointHost = m_pointCursor2;
      //
      //       //            _defer_translate_to_absolute_coordinates_unlocked(pointCursor);
      //
      //       pmouse->m_pointAbsolute = m_pointCursor2;
      //
      //    }
      // }

      pmouse->m_Δ = (short)(-pscroll->delta_y*120.f);
      
      if(pmouse->m_Δ == 0)
      {

            if (pscroll->direction == GDK_SCROLL_UP) 
            {
				
               pmouse->m_Δ = 120;
               
            }
            else if (pscroll->direction == GDK_SCROLL_DOWN) 
            {
				
               pmouse->m_Δ = -120;
               
		}
		
	  }

      message_handler(pmouse);

      return false;

   }



   void window::_on_text(const ::scoped_string& scopedstr)
   {

      ::cast<::user::interaction> target = m_pacmeuserinteraction;
      if (!target) return;
      ::pointer<window> window = this;
      ::string text(scopedstr);
      // IM text must stay ordered with the queued key-down/key-up events.
      target->user_post([window, text]() { window->on_text(text.c_str(), text.size()); });

   }


   //void window::create_window(::windowing::window * pimpl)
   void window::create_window(::enum_parallelization eparallelization)
   {


      ::windowing::window::create_window(eparallelization);


      //
      //      bool bOk = false;
      //
      //      main_send([this, &bOk]()
      //                {
      //
      //                   ::cast < ::user::interaction > puserinteraction = m_pacmeuserinteraction;
      //
      //{
      //_synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
      //
      //auto pusersystem = puserinteraction->m_pusersystem;
      //
      //puserinteraction->m_bMessageWindow = false;
      //
      //auto pwindowing = gtk3_windowing();
      //
      //auto pdisplay = pwindowing->display();
      //
      //// auto pwldisplay = pdisplay->m_pwldisplay;
      ////
      //// if (pwldisplay == nullptr)
      //// {
      ////
      ////    fprintf(stderr, "ERROR: Could not open display\n");
      ////
      ////    bOk = false;
      ////
      ////    //return ::success;
      ////    throw ::exception(error_failed);
      ////
      //// }
      //
      //                      ::cast < ::user::interaction > puserinteraction = m_pacmeuserinteraction;
      //
      ////puserinteraction->m_pwindow = this;
      //
      //// if(::is_null(m_pwindow->puserinteraction->m_pwindow))
      //// {
      //
      ////    printf("m_pwindow->puserinteraction->m_pwindow is null!! (0x%x)\n", m_pwindow->puserinteraction->m_pwindow);
      ////    printf("m_pwindow->puserinteraction (0x%x)\n", m_pwindow->puserinteraction.m_p);
      //
      //// }
      //// else
      //// {
      //
      ////    printf("m_pwindow->puserinteraction->m_pwindow is set!! (0x%x)\n", m_pwindow->puserinteraction->m_pwindow);
      ////    printf("m_pwindow->puserinteraction (0x%x)\n", m_pwindow->puserinteraction.m_p);
      //
      //// }
      //
      //// fflush(stdout);
      //
      ////puserinteraction->puserinteractionTopLevel =
      ////puserinteraction;
      //
      ////m_pdisplaybase = pdisplay;
      //
      //// m_pdisplaybase = pdisplay;
      //
      ////information() << "window::create_window m_pdisplay : " << (::iptr)m_pdisplaybase.m_p;
      //
      //// information() << "window::create_window m_pdisplaybase : " << (::iptr) m_pdisplaybase.m_p;
      //
      ////pimpl->m_pwindow = this;
      //
      //// printf("pimpl->m_pwindow.m_p (0x%x)\n", pimpl->m_pwindow.m_p);
      //// printf("pimpl->m_pwindow.m_pelement (0x%x)\n", pimpl->m_pwindow.m_pelement);
      //
      //// display_lock displaylock(pdisplayx11->Display());
      //
      //int x = puserinteraction->const_layout().sketch().origin().x;
      //
      //int y = puserinteraction->const_layout().sketch().origin().y;
      //
      //int cx = puserinteraction->const_layout().sketch().width();
      //
      //int cy = puserinteraction->const_layout().sketch().height();
      //
      //bool bVisible = puserinteraction->const_layout().sketch().is_screen_visible();
      //
      ////puserinteractionbase = m_pwindow->puserinteraction;
      //
      ////      if(pusersystem)
      ////      {
      ////
      ////         if (pusersystem->m_createstruct.x <= 0)
      ////         {
      ////
      ////            x = pusersystem->m_createstruct.x;
      ////
      ////         }
      ////
      ////         if (pusersystem->m_createstruct.y <= 0)
      ////         {
      ////
      ////            y = pusersystem->m_createstruct.y;
      ////
      ////         }
      ////
      ////         if (pusersystem->m_createstruct.cx <= 0)
      ////         {
      ////
      ////            cx = 1;
      ////
      ////         }
      ////
      ////         if (pusersystem->m_createstruct.cy <= 0)
      ////         {
      ////
      ////            cy = 1;
      ////
      ////         }
      ////
      ////         if (pusersystem->m_createstruct.style & WS_VISIBLE)
      ////         {
      ////
      ////            bVisible = true;
      ////
      ////         }
      ////
      ////      }
      //
      //if (cx <= 0)
      //{
      //
      //cx = 1;
      //}
      //
      //if (cy <= 0)
      //{
      //
      //cy = 1;
      //}
      //
      //{
      //
      //m_pointWindow.x = x;
      //
      //m_pointWindow.y = y;
      //}
      //
      //// m_pointWindowBestEffort.x = x;
      //
      //// m_pointWindowBestEffort.y = y;
      //
      //m_sizeWindow.cx = cx;
      //
      //m_sizeWindow.cy = cy;
      //
      //_create_window();
      ////
      ////         //auto rectangleWindow = ::i32_rectangle_dimension(x, y, cx, cy);
      ////
      ////         //m_pwindow->puserinteraction->place(rectangleWindow);
      ////         m_pgtkwidget = gtk_window_new(GTK_WINDOW_TOPLEVEL);
      ////
      ////         gtk_window_set_decorated(GTK_WINDOW(m_pgtkwidget), false);
      ////
      ////         GdkScreen *screen = gtk_widget_get_screen(m_pgtkwidget);
      ////         GdkVisual *visual = gdk_screen_get_rgba_visual(screen);
      ////         if (visual != NULL) {
      ////            gtk_widget_set_visual(m_pgtkwidget, visual);
      ////         }
      ////
      ////
      ////      // Enable transparency by setting the window as app-paintable
      ////      gtk_widget_set_app_paintable(m_pgtkwidget, TRUE);
      ////
      ////         //int w = m_pwindow->puserinteraction->const_layout().sketch().size().cx;
      ////         //int h = m_pwindow->puserinteraction->const_layout().sketch().size().cy;
      ////
      ////         cx = maximum(cx, 300);
      ////         cy = maximum(cy, 300);
      ////
      ////         // Set window size
      ////         gtk_window_set_default_size(GTK_WINDOW(m_pgtkwidget), cx, cy);
      ////
      ////
      ////         gtk_window_move(GTK_WINDOW(m_pgtkwidget), x, y);
      ////         gtk_window_resize(GTK_WINDOW(m_pgtkwidget), cx, cy);
      ////
      ////
      ////         // Create drawing area
      ////         m_pdrawingarea = gtk_drawing_area_new();
      ////         gtk_container_add(GTK_CONTAINER(m_pgtkwidget), m_pdrawingarea);
      ////
      ////         // Connect the draw happening to the callback function
      //// //        g_signal_connect(G_OBJECT(m_pdrawingarea), "draw", G_CALLBACK(on_draw_event), this);
      ////
      //////
      //////gtk_drawing_area_set_draw_func (
      //////  GTK_DRAWING_AREA(m_pdrawingarea),
      //////  GtkDrawingAreaDrawFunc ,
      //////  this,
      //////  nullptr
      //////);
      //////
      ////         // Connect the size-allocate signal to handle window resize happenings
      ////         g_signal_connect(m_pgtkwidget, "size-allocate", G_CALLBACK(on_size_allocate), this);
      ////
      ////         // Handle the custom resizing
      ////         //ResizeData resize_data = {FALSE, RESIZE_NONE, 0, 0, 0, 0};
      ////
      ////         // Connect happening handlers for resizing
      ////         g_signal_connect(G_OBJECT(m_pgtkwidget), "button-press-happening", G_CALLBACK(on_button_press), this); g_signal_connect(G_OBJECT(m_pgtkwidget), "button-release-happening", G_CALLBACK(on_button_release), this); g_signal_connect(G_OBJECT(m_pgtkwidget), "motion-notify-happening", G_CALLBACK(on_motion_notify), this);
      ////         g_signal_connect(G_OBJECT(m_pgtkwidget), "enter-notify-happening", G_CALLBACK(on_enter_notify), this);
      ////
      ////         g_signal_connect(G_OBJECT(m_pgtkwidget), "window-state-happening", G_CALLBACK(on_window_state), this);
      ////         // Set happenings to capture motion and button happenings
      ////         gtk_widget_set_events(m_pgtkwidget,
      ////            GDK_BUTTON_PRESS_MASK
      ////            | GDK_BUTTON_RELEASE_MASK
      ////            | GDK_POINTER_MOTION_MASK
      ////            | GDK_STRUCTURE_MASK);
      ////
      ////         // Connect the draw happening to the drawing callback function
      ////         g_signal_connect(G_OBJECT(m_pgtkwidget), "draw", G_CALLBACK(on_window_draw), this);
      ////
      ////
      ////         set_oswindow(this);
      ////
      ////         //set_os_data((void *) m_pwlsurface);
      ////
      ////
      ////         //_enable_net_wm_sync();
      ////
      ////         //pimpl->set_os_data((::windowing::window *)this);
      ////
      ////         //set_os_data(LAYERED_X11, (::windowing_gtk3::window *)this);
      ////
      ////         //pimpl->set_os_data(LAYERED_X11, (::windowing_gtk3::window *)this);
      ////
      ////         puserinteraction->m_pinteractionimpl = pimpl;
      ////
      ////         puserinteraction->increment_reference_count(
      ////            REFERENCING_DEBUGGING_P_NOTE(this, "native_create_window"));
      ////
      //////         auto papp = get_app();
      //////
      //////         if (!(puserinteraction->m_ewindowflag & e_window_flag_satellite_window))
      //////         {
      //////
      //////            auto psystem = system();
      //////
      //////            string strApplicationServerName = psystem->get_application_server_name();
      //////
      //////            set_wm_class(strApplicationServerName);
      //////
      //////            //         XClassHint * pupdate = XAllocClassHint();
      //////            //
      //////            //         auto psystem = system();
      //////            //
      //////            //         string strApplicationServerName = psystem->get_application_server_name();
      //////            //
      //////            //         pupdate->res_class = (char *) (const_char_pointer )strApplicationServerName;
      //////            //
      //////            //         pupdate->res_name = (char *) (const_char_pointer )strApplicationServerName;
      //////            //
      //////            //         XSetClassHint(display, window, pupdate);
      //////            //
      //////            //         XFree(pupdate);
      //////
      //////         }
      //////
      //////         // if(::is_null(m_pwindow->puserinteraction->m_pwindow))
      //////         // {
      //////
      //////         //    printf("m_pwindow->puserinteraction->m_pwindow is null!! (4) (0x%x)\n", m_pwindow->puserinteraction->m_pwindow); /         //    printf("m_pwindow->puserinteraction (0x%x)\n", m_pwindow->puserinteraction.m_p);
      //////
      //////         // }
      //////         // else
      //////         // {
      //////
      //////         //    printf("m_pwindow->puserinteraction->m_pwindow is set!! (4) (0x%x)\n", m_pwindow->puserinteraction->m_pwindow); /         //    printf("m_pwindow->puserinteraction (0x%x)\n", m_pwindow->puserinteraction.m_p);
      //////
      //////         // }
      //////
      //////         // fflush(stdout);
      //////
      //////
      //////#ifndef RASPBERRYPIOS
      //////
      //////         if (pwindowing->m_pSnLauncheeContext != nullptr && !papp->m_bSnLauncheeSetup)
      //////         {
      //////
      //////            //papp->os_on_start_application();
      //////
      //////            on_sn_launch_context(pwindowing->m_pSnLauncheeContext, window);
      //////
      //////            papp->m_bSnLauncheeSetup = true;
      //////
      //////         }
      //////
      //////#endif
      //////
      //////         if (puserinteraction->m_ewindowflag & e_window_flag_dock_window)
      //////         {
      //////
      //////            wm_dockwindow(true);
      //////
      //////         } else if (puserinteraction->m_ewindowflag & e_window_flag_desktop_window)
      //////         {
      //////
      //////            wm_desktopwindow(true);
      //////
      //////         } else if (puserinteraction->const_layout().sketch().activation() & ::user::e_activation_on_center_of_screen) /         {
      //////
      //////            wm_centerwindow(true);
      //////
      //////         } else if (puserinteraction->m_ewindowflag & e_window_flag_satellite_window
      //////                    || puserinteraction->m_bToolWindow)
      //////         {
      //////
      //////            wm_toolwindow(true);
      //////
      //////         } else
      //////         {
      //////
      //////            wm_normalwindow();
      //////
      //////         }
      ////
      ////         //m_px11data->m_pgdkwindow = gdk_x11_window_foreign_new_for_display(gdk_display_get_default(), window);
      ////
      //////         ::Window root = 0;
      //////
      //////         ::Window * pchildren = nullptr;
      //////
      //////         ::u32 ncount = 0;
      //////
      //////         XQueryTree(display, window, &root, &m_parent, &pchildren, &ncount);
      //////
      //////         if (pchildren != nullptr)
      //////         {
      //////
      //////            XFree(pchildren);
      //////
      //////         }
      //////
      //////         htask htask = ::get_current_htask();
      //////
      //////         m_htask = htask;
      //////
      //////         if (!XGetWindowAttributes(Display(), Window(), &m_px11data->m_attr))
      //////         {
      //////
      //////            information() << "freebsd::interaction_impl::_native_create_window_ex XGetWindowAttributes failed.";
      //////
      //////         }
      //////
      //////         int event_base, error_base, major_version, minor_version;
      //////
      //////         pimpl->m_bComposite = XGetSelectionOwner(Display(), x11_display()->intern_atom("_NET_WM_CM_S0", True));
      //////
      //////         string strName;
      //////
      //////         //      if (pusersystem && pusersystem->m_createstruct.lpszName != nullptr && strlen(pusersystem->m_createstruct.lpszName) > 0) /         //      { /         // /         // strName = pusersystem->m_createstruct.lpszName; /         // /         //      }
      //////
      //////         //if(strName.is_empty())
      //////         //{
      ////
      //////         string strWindowText = puserinteraction->get_window_text();
      //////
      //////         if (strWindowText.has_character())
      //////         {
      //////
      //////            strName = strWindowText;
      //////
      //////         }
      //////
      //////         //}
      //////
      //////         if (strName.has_character())
      //////         {
      //////
      //////            XStoreName(Display(), Window(), strName);
      //////
      //////         }
      ////
      ////         // if(::is_null(m_pwindow->puserinteraction->m_pwindow))
      ////         // {
      ////
      ////         //    printf("m_pwindow->puserinteraction->m_pwindow is null!!(5) (0x%x)\n", m_pwindow->puserinteraction->m_pwindow);
      ////         //    printf("m_pwindow->puserinteraction (0x%x)\n", m_pwindow->puserinteraction.m_p);
      ////
      ////         // }
      ////         // else
      ////         // {
      ////
      ////         //    printf("m_pwindow->puserinteraction->m_pwindow is set!!(5) (0x%x)\n", m_pwindow->puserinteraction->m_pwindow);
      ////         //    printf("m_pwindow->puserinteraction (0x%x)\n", m_pwindow->puserinteraction.m_p);
      ////
      ////         // }
      ////
      ////         // fflush(stdout);
      //
      ////puserinteraction->__defer_set_owner_to_impl();
      //
      //bamf_set_icon();
      //
      ////_wm_nodecorations(0);
      //
      //// if (pusersystem->m_createstruct.style & WS_VISIBLE)
      //if (bVisible)
      //{
      //
      //map_window();
      //}
      //else
      //{
      //
      //puserinteraction->const_layout().window().display() = e_display_none;
      //}
      //
      ////         //if(m_px11data->m_attr.map_state != IsUnmapped)
      ////         {
      ////
      ////            if (!attr.override_redirect)
      ////            {
      ////
      ////               auto edisplay = puserinteraction->const_layout().sketch().display();
      ////
      ////               if (is_docking_appearance(edisplay))
      ////               {
      ////
      ////                  // window managers generally "don't like" windows that starts "docked/snapped".
      ////                  // initial (XCreateWindow) i32_size and position maybe not be honored.
      ////                  // so requesting the same change again in a effort to set the "docked/snapped" i32_size and position.
      ////
      ////                  //set_window_position(e_zorder_top, pusersystem->m_createstruct.x, pusersystem->m_createstruct.y,
      ////                  //                  pusersystem->m_createstruct.cx, pusersystem->m_createstruct.cy, SWP_SHOWWINDOW);
      ////
      ////                  set_window_position(e_zorder_top, x, y, cx, cy, ::user::e_activation_set_active, false, false, false,
      ////                                      edisplay);
      ////
      ////               }
      ////
      ////            }
      ////
      ////         }
      //}
      //
      //bOk = true;
      //
      //});
      //
      //      displaylock.unlock();
      //
      //      //if(pshowwindow->m_bShow)
      //      {
      //
      //         //::i32_rectangle rect32;
      //
      //         //(::window_rectangle((oswindow) get_handle(), rect32))
      //         {
      //
      //
      //            if (get_session() != nullptr)
      //            {
      //
      //               // Initial position of window below the cursor position
      //               // with invalid (empty) size.
      //               // (Hinting for monitor placement, if no stored information
      //               // available).
      //
      //               if (puserinteraction->const_layout().sketch().display() == e_display_undefined)
      //               {
      //
      //                  auto pointCursor = get_cursor_position();
      //
      //                  puserinteraction->set_position(pointCursor);
      //
      //                  puserinteraction->set_size({0, 0});
      //
      //               }
      //
      //            }
      //
      //         }
      //
      //         //   }
      //
      //         //});
      //         //}
      //
      //      }
      //
      //       if(::is_null(m_pwindow->puserinteraction->m_pwindow))
      //       {
      //
      //          printf("m_pwindow->puserinteraction->m_pwindow is null!! (6)(0x%x)\n", m_pwindow->puserinteraction->m_pwindow);
      //          printf("m_pwindow->puserinteraction (0x%x)\n", m_pwindow->puserinteraction.m_p);
      //
      //       }
      //       else
      //       {
      //
      //          printf("m_pwindow->puserinteraction->m_pwindow is set!! (6)(0x%x)\n", m_pwindow->puserinteraction->m_pwindow);
      //          printf("m_pwindow->puserinteraction (0x%x)\n", m_pwindow->puserinteraction.m_p);
      //
      //       }
      //
      //       fflush(stdout);
      //
      //
      //      if (bOk)
      //      {
      //
      //         //auto lresult = puserinteraction->send_message(e_message_create, 0, (lparam) &pusersystem->m_createstruct);
      //
      //         // if(::is_null(puserinteraction->m_pwindow))
      //         // {
      //
      //         //    printf("puserinteraction->m_pwindow is null!! (7) (0x%x)\n", puserinteraction->m_pwindow);
      //         //    printf("puserinteraction (0x%x)\n", puserinteraction.m_p);
      //
      //         // }
      //         // else
      //         // {
      //
      //         //    printf("puserinteraction->m_pwindow is set!! (7) (0x%x)\n", m_pwindow->puserinteraction->m_pwindow);
      //         //    printf("puserinteraction (0x%x)\n", puserinteraction.m_p);
      //
      //         // }
      //
      //         // fflush(stdout);
      //
      //         // auto & pwindowInteraction = puserinteraction->m_pwindow;
      //
      //         // printf("pwindowInteraction (7B) (0x%x)\n", pwindowInteraction);
      //         // printf("&pwindowInteraction (7BA) (0x%x)\n", &pwindowInteraction);
      //
      //         // fflush(stdout);
      //
      //// // https://stackoverflow.com/questions/23367775/pragma-packshow-with-gcc - Morten Jensen
      ////       /*
      ////    The static_assert macro will generate an error at compile-time, if the predicate is false
      ////    but will only work for predicates that are resolvable at compile-time!
      //
      ////    E.g.: to assert the size of a data structure, static_assert(sizeof(struct_t) == 10)
      //// */
      //// #define STATIC_ASSERT(COND,MSG)      typedef char static_assertion_##MSG[(!!(COND))*2-1]
      //// /* token pasting madness: */
      //// #define COMPILE_TIME_ASSERT3(X,L)     STATIC_ASSERT(X,at_line_##L)             /* add line-number to error message for better warnings, especially GCC will tell the name of the variable as well */
      //// #define COMPILE_TIME_ASSERT2(X,L)     COMPILE_TIME_ASSERT3(X, L)               /* expand line-number */
      //// #define static_assert(X)              COMPILE_TIME_ASSERT2(X, __LINE__)        /* call with line-number macro */
      //
      //// #define PACKED  __attribute__ ((gcc_struct, __packed__))
      //
      //// typedef struct {
      ////   uint8_t bytes[3];
      ////   uint32_t looong;
      //// } PACKED struct_t;
      //// static_assert(sizeof(struct_t) == 8);
      //
      ////  typedef struct {
      ////    uint8_t bytes[3];
      ////    uint32_t looong;
      ////  } struct_t2;
      //// // static_assert(sizeof(struct_t) == 8);
      //
      //// printf("sizeof(struct_t2) = %d\n", sizeof(struct_t2));
      //
      //
      ////       #ifdef _DEBUG
      ////       printf("_DEBUG defined\n");
      ////       #else
      ////       printf("_DEBUG not defined\n");
      ////       #endif
      //
      ////       #ifdef RASPBERRYPIOS
      ////       printf("RASPBERRYPIOS defined\n");
      ////       #else
      ////       printf("RASPBERRYPIOS not defined\n");
      ////       #endif
      //         //::windowing::window *pimpl = m_pwindow;
      //
      //#ifdef REPORT_OFFSET
      //
      //         printf("(7BB) offset of m_timeFocusStart in ::user::interaction_base = %d\n", offsetof(::user::interaction_base,m_timeFocusStart));
      //         printf("(7BB) offset of m_bExtendOnParent in ::user::interaction = %d\n", offsetof(::user::interaction, m_bExtendOnParent));
      //         printf("(7BB) offset of m_pwindow in ::user::interaction = %d\n", offsetof(::user::interaction, m_pwindow));
      //         printf("(7BB) offset of m_pImpl2 in ::windowing::window = %d\n", offsetof(::windowing::window, m_pImpl2));
      //         printf("(7BB) offset of m_timeLastExposureAddUp in ::windowing::window = %d\n", offsetof(::windowing::window, m_timeLastExposureAddUp));
      //         printf("(7BB) offset of m_strBitmapSource in ::windowing::window = %d\n", offsetof(::windowing::window, m_strBitmapSource));
      //         printf("(7BB) offset of m_bCursorRedraw in ::windowing::window = %d\n", offsetof(::windowing::window, m_bCursorRedraw));
      //         printf("(7BB) offset of m_bLockWindowUpdate in ::windowing::window = %d\n", offsetof(::windowing::window, m_bLockWindowUpdate));
      //         printf("(7BB) offset of m_bOkToUpdateScreen in ::windowing::window = %d\n", offsetof(::windowing::window, m_bOkToUpdateScreen));
      //         printf("(7BB) offset of m_sizeDrawn in ::windowing::window = %d\n", offsetof(::windowing::window, m_sizeDrawn));
      //         printf("(7BB) offset of m_pthreadMouseLeave in ::windowing::window = %d\n", offsetof(::windowing::window, m_pthreadMouseLeave));
      //         printf("(7BB) offset of m_bPointInside in ::windowing::window = %d\n", offsetof(::windowing::window, m_bPointInside));
      //         printf("(7BB) offset of m_pwindow in ::windowing::window = %d\n", offsetof(::windowing::window, m_pwindow));
      //
      //#endif
      //
      //         ::cast < ::user::interaction > puserinteraction = m_pacmeuserinteraction;
      //
      //         auto lresult = puserinteraction->send_message(e_message_create, 0, 0);
      //
      //         if (lresult == -1)
      //         {
      //
      //            throw ::exception(error_failed);
      //
      //         }
      //
      //         puserinteraction->m_ewindowflag |= e_window_flag_window_created;
      //
      //         puserinteraction->set_flag(e_flag_task_started);
      //
      //         //auto lresult2 = puserinteraction->send_message(e_message_after_create, 0, 0);
      //
      //      }
      //

      ::cast<::user::interaction> puserinteraction = m_pacmeuserinteraction;

      if (puserinteraction)
      {

         if (!(puserinteraction->m_ewindowflag & e_window_flag_window_created))
         {

            throw ::exception(error_failed);

         }

      }

   }


   void window::_create_window()
   {

      ::cast<::user::interaction> puserinteraction = m_pacmeuserinteraction;

      bool bVisible = true;

      if (puserinteraction)
      {

         int x, y, cx, cy;

         x = puserinteraction->const_layout().sketch().origin().x;

         y = puserinteraction->const_layout().sketch().origin().y;

         cx = puserinteraction->const_layout().sketch().width();

         cy = puserinteraction->const_layout().sketch().height();

         bVisible = puserinteraction->const_layout().sketch().is_screen_visible();


         //puserinteractionbase = m_pwindow->puserinteraction;

         //      if(pusersystem)
         //      {
         //
         //         if (pusersystem->m_createstruct.x <= 0)
         //         {
         //
         //            x = pusersystem->m_createstruct.x;
         //
         //         }
         //
         //         if (pusersystem->m_createstruct.y <= 0)
         //         {
         //
         //            y = pusersystem->m_createstruct.y;
         //
         //         }
         //
         //         if (pusersystem->m_createstruct.cx <= 0)
         //         {
         //
         //            cx = 1;
         //
         //         }
         //
         //         if (pusersystem->m_createstruct.cy <= 0)
         //         {
         //
         //            cy = 1;
         //
         //         }
         //
         //         if (pusersystem->m_createstruct.style & WS_VISIBLE)
         //         {
         //
         //            bVisible = true;
         //
         //         }
         //
         //      }

         if (cx <= 0)
         {

            cx = 1;
         }

         if (cy <= 0)
         {

            cy = 1;
         }

         {

            m_pointWindow.x = x;

            m_pointWindow.y = y;
         }

         // m_pointWindowBestEffort.x = x;

         // m_pointWindowBestEffort.y = y;

         m_sizeWindow.cx = cx;

         m_sizeWindow.cy = cy;

      }
      else
      {

         // x = m_pacmeuserinteraction->get_rectangle().left;
         //
         // y = puserinteraction->const_layout().sketch().origin().y;
         //
         // cx = puserinteraction->const_layout().sketch().width();
         //
         // cy = puserinteraction->const_layout().sketch().height();
         //
         // bVisible = puserinteraction->const_layout().sketch().is_screen_visible();
         //
         //
      }


      ::gtk3::acme::windowing::window::_create_window();

      /* Create an input method context for pre-edit handling */
      m_pimcontext = gtk_im_multicontext_new();

      /* Connect the preedit-changed signal to capture intermediate results */

      auto pgdkwindow = gtk_widget_get_window(m_pgtkwidget);

      gtk_im_context_set_client_window(m_pimcontext, pgdkwindow);

      // Connect to signals
      g_signal_connect(m_pimcontext, "preedit-changed", G_CALLBACK(on_preedit_changed), this);
      g_signal_connect(m_pimcontext, "commit", G_CALLBACK(on_commit), this);
      g_signal_connect(m_pimcontext, "preedit-start", G_CALLBACK(on_preedit_start), this);
      g_signal_connect(m_pimcontext, "preedit-end", G_CALLBACK(on_preedit_end), this);


		_enable_mouse_wheel_messages();

      if (!puserinteraction || !(puserinteraction->m_ewindowflag & e_window_flag_destroyed))
      {

         bamf_set_icon();

         //_wm_nodecorations(0);

         // if (pusersystem->m_createstruct.style & WS_VISIBLE)
         if (bVisible)
         {

            map_window();

         }
         else
         {

            if (puserinteraction)
            {

               puserinteraction->const_layout().window().display() = e_display_none;

            }

         }

         ::cast<::user::interaction> puserinteraction = m_pacmeuserinteraction;

         if (puserinteraction)
         {

            auto lresult = puserinteraction->send_message(::user::e_message_create, 0, 0);

            if (lresult == -1)
            {

               throw ::exception(error_failed);

            }

            puserinteraction->m_ewindowflag |= e_window_flag_window_created;

         }

         m_pacmeuserinteraction->set_flag(e_flag_task_started);

         //auto lresult2 = puserinteraction->send_message(e_message_after_create, 0, 0);

      }

   }


   void window::destroy()
   {

      ::windowing_posix::window::destroy();

      //::wayland::micro::window_base::destroy();

   }


   //   void window::__map()
   //   {
   //
   //      if (m_pxdgtoplevel != nullptr || m_pxdgpopup != nullptr)
   //      {
   //
   //         return;
   //
   //      }
   //
   //      information() << "windowing_gtk3::window::__map";
   //
   //      ::minimum(m_sizeConfigure.cx);
   //
   //      ::minimum(m_sizeConfigure.cy);
   //
   //      m_bDoneFirstMapping = false;
   //
   //      //m_bXdgInitialConfigure = false;
   //
   //      m_uLastRequestSerial = 0;
   //
   //      m_uLastConfigureSerial = 0;
   //
   //      m_uLastAckSerial = 0;
   //
   //      auto pdisplaywayaland = dynamic_cast < ::windowing_gtk3::display * > (m_pdisplay.m_p);
   //
   //      m_pwlsurface = wl_compositor_create_surface(pdisplaywayaland->m_pwlcompositor);
   //
   //      if (m_pwlsurface == NULL)
   //      {
   //
   //         error() << "Can't create wayland surface";
   //
   //         throw ::exception(::error_failed);
   //
   //      }
   //      else
   //      {
   //
   //         information() << "Created wayland surface";
   //
   //      }
   //
   //      auto puserinteractionOwner = m_pwindow->puserinteraction->puserinteractionOwner;
   //
   ////      if(puserinteractionOwner)
   ////      {
   ////
   ////         ::pointer < window > pwindowOwner = puserinteractionOwner->window();
   ////
   ////         if(pwindowOwner->m_pwlsurface)
   ////         {
   ////
   ////            m_pwlsubsurface = wl_subcompositor_get_subsurface(
   ////               pdisplaywayaland->m_pwlsubcompositor,
   ////               m_pwlsurface,
   ////               pwindowOwner->m_pwlsurface);
   ////
   ////            if(m_pwlsubsurface)
   ////            {
   ////
   ////               information() << "Created wayland subsurface";
   ////
   ////            }
   ////            else
   ////            {
   ////
   ////               information() << "Failed to create wayland subsurface";
   ////
   ////               wl_subsurface_set_desync(m_pwlsubsurface);
   ////
   ////            }
   ////
   ////         }
   ////
   ////      }
   //
   //      //wl_surface_add_listener(m_pwlsurface, &g_wl_surface_listener, this);
   //
   //      pdisplaywayaland->m_windowmap[m_pwlsurface] = this;
   //
   //      auto pxdgwmbase = pdisplaywayaland->m_pxdgwmbase;
   //
   //      information() << "pxdgwmbase : " << (::iptr) pxdgwmbase;
   //
   //      if (!m_pwlsubsurface)
   //      {
   //
   //         m_pxdgsurface = xdg_wm_base_get_xdg_surface(pxdgwmbase, m_pwlsurface);
   //
   //         if (m_pxdgsurface == NULL)
   //         {
   //
   //            pdisplaywayaland->m_windowmap.erase_item(m_pwlsurface);
   //
   //            error() << "Can't create shell surface";
   //
   //            throw ::exception(::error_failed);
   //
   //         }
   //         else
   //         {
   //
   //            information() << "Created shell surface";
   //
   //         }
   //
   //         xdg_surface_add_listener(m_pxdgsurface, &xdg_surface_listener, this);
   //
   //      }
   //
   //      if (puserinteractionOwner)
   //      {
   //
   //         m_pxdgpositioner = xdg_wm_base_create_positioner(pxdgwmbase);
   //
   //         auto p = m_pwindow->puserinteraction->const_layout().sketch().origin();
   //
   //         if (m_pwindow->puserinteraction)
   //         {
   //
   //            if (m_pwindow->puserinteraction->get_parent())
   //            {
   //
   //               m_pwindow->puserinteraction->get_parent()->client_to_host()(p);
   //
   //            }
   //
   //         }
   //
   //         m_pointWindow = p;
   //
   //         xdg_positioner_set_offset(m_pxdgpositioner,
   //                                   m_pointWindow.x,
   //                                   m_pointWindow.y);
   //
   //         information() << "xdg_positioner_set_offset " << m_pointWindow;
   //
   //         ::pointer<window> pwindowOwner = puserinteractionOwner->window();
   //
   ////         if(pwindowOwner->m_pwlsurface)
   //         //       {
   //
   //         /* Assign the popup role */
   //         //data->shell_surface.xdg.roleobj.popup.popup = xdg_surface_get_popup(data->shell_surface.xdg.surface,
   //         //                                                                  focuseddata->shell_surface.xdg.surface,
   //         //                                                                data->shell_surface.xdg.roleobj.popup.positioner);
   //
   //
   //         m_pxdgpopup = xdg_surface_get_popup(m_pxdgsurface, pwindowOwner->m_pxdgsurface, m_pxdgpositioner);
   //
   //         xdg_popup_add_listener(m_pxdgpopup, &popup_listener_xdg, this);
   //
   //      }
   //      else
   //      {
   //
   //
   //         m_pxdgtoplevel = xdg_surface_get_toplevel(m_pxdgsurface);
   //
   //         if (m_pxdgtoplevel == NULL)
   //         {
   //
   //            pdisplaywayaland->m_windowmap.erase_item(m_pwlsurface);
   //
   //            error() << "Can't create toplevel";
   //
   //            throw ::exception(::error_failed);
   //
   //         }
   //         else
   //         {
   //
   //            information() << "Created toplevel";
   //
   //         }
   //
   //         xdg_toplevel_add_listener(m_pxdgtoplevel, &g_xdg_toplevel_listener, this);
   //
   //      }
   //
   //      //m_pointWindow.x = x;
   //
   //      //m_pointWindow.y = y;
   //
   //      //auto x = m_pointWindowBestEffort.x;
   //
   //      //auto y = m_pointWindowBestEffort.y;
   //
   //      auto x = m_pointWindow.x;
   //
   //      auto y = m_pointWindow.y;
   //
   //      auto cx = m_sizeWindow.cx;
   //
   //      auto cy = m_sizeWindow.cy;
   //
   //      if (m_pxdgsurface)
   //      {
   //
   //         xdg_surface_set_window_geometry(m_pxdgsurface, x, y, cx, cy);
   //
   //      }
   //
   //      auto pimpl = m_pwindow;
   //
   //
   //      if (m_pxdgtoplevel)
   //      {
   //
   //         if (!(puserinteraction->m_ewindowflag & e_window_flag_satellite_window))
   //         {
   //
   //            auto psystem = system();
   //
   //            string strApplicationServerName = psystem->get_application_server_name();
   //
   //            xdg_toplevel_set_app_id(m_pxdgtoplevel, strApplicationServerName);
   //
   //         }
   //
   //      }
   //
   //      string strWindowText = puserinteraction->get_window_text();
   //
   ////         if (strWindowText.has_character())
   ////         {
   ////
   ////            strName = strWindowText;
   ////
   ////         }
   //
   //      //}
   //
   //      if (strWindowText.has_character())
   //      {
   //
   //         xdg_toplevel_set_title(m_pxdgtoplevel, strWindowText);
   //
   //      }
   //
   //      m_timeLastConfigureRequest.Now();
   //
   //      m_uLastRequestSerial = m_uLastConfigureSerial;
   //
   //      wl_surface_commit(m_pwlsurface);
   //
   //      //m_timeLastConfigureRequest += 1_s;
   //
   //      while (!m_bXdgInitialConfigure)
   //      {
   //
   //         //wl_display_flush(pdisplaywayaland->m_pwldisplay);
   //
   //         wl_display_dispatch(pdisplaywayaland->m_pwldisplay);
   //
   //         //wl_display_dispatch(pdisplaywayaland->m_pwldisplay);
   //
   //         //wl_display_roundtrip(pdisplaywayaland->m_pwldisplay);
   //
   //      }
   //
   //   }
   //
   //
   //   void window::__unmap()
   //   {
   //
   //      information() << "windowing_gtk3::window::__unmap";
   //
   //      if (m_pwlsurface != nullptr)
   //      {
   //
   //         /* Detach any previous buffers before resetting everything, otherwise when
   //         * calling this a second time you'hi get an annoying protocol error
   //         */
   //         wl_surface_attach(m_pwlsurface, NULL, 0, 0);
   //         wl_surface_commit(m_pwlsurface);
   //
   //      }
   //
   //      if (m_pxdgtoplevel != nullptr)
   //      {
   //
   //         xdg_toplevel_destroy(m_pxdgtoplevel);
   //
   //         m_pxdgtoplevel = nullptr;
   //
   //      }
   //
   //
   //      if (m_pxdgpopup != nullptr)
   //      {
   //
   //         xdg_popup_destroy(m_pxdgpopup);
   //
   //         m_pxdgpopup = nullptr;
   //
   //      }
   //
   //      if (m_pxdgpositioner != nullptr)
   //      {
   //
   //         xdg_positioner_destroy(m_pxdgpositioner);
   //
   //         m_pxdgpositioner = nullptr;
   //
   //      }
   //
   //      if (m_pxdgsurface != nullptr)
   //      {
   //
   //         xdg_surface_destroy(m_pxdgsurface);
   //
   //         m_pxdgsurface = nullptr;
   //
   //      }
   //
   //      if (m_pwlsubsurface != nullptr)
   //      {
   //
   //         wl_subsurface_destroy(m_pwlsubsurface);
   //
   //         m_pwlsubsurface = nullptr;
   //
   //      }
   //
   //      if (m_pwlsurface != nullptr)
   //      {
   //
   //         wl_surface_destroy(m_pwlsurface);
   //
   //         m_pwlsurface = nullptr;
   //
   //      }
   //
   //   }


   void window::set_wm_class(const_char_pointer psz)
   {

      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      //      m_strWMClass = psz;
      //
      //      display_lock displaylock(x11_display()->__x11_display());
      //
      //      XClassHint classHint;
      //
      //      classHint.res_name = (char *) (const_char_pointer )m_strWMClass;
      //
      //      classHint.res_class = (char *) (const_char_pointer )m_strWMClass;
      //
      //      XSetClassHint(Display(), Window(), &classHint);

   }


   int window::map_window()
   {

      int i = 0;

      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
      gtk_widget_show_all(m_pgtkwidget);
      //      {
      //
      //         windowing_output_debug_string("\nwindow::map_window");
      //
      //         display_lock displaylock(x11_display()->__x11_display());
      //
      //         i = XMapWindow(Display(), Window());
      //
      //      }
      //
      //      //#ifdef WITH_SN
      //
      //      auto pwindowing = x11_windowing();
      //
      //      //  if (pwindowing->m_pSnLauncheeContext != nullptr)
      //      if (!pwindowing->m_bFirstWindowMap)
      //      {
      //
      //         pwindowing->m_bFirstWindowMap = true;
      //
      //         auto psystem = system();
      //
      //         auto pnode = psystem->node();
      //
      //         pnode->defer_notify_startup_complete();
      //
      //         on_sn_launch_complete(pwindowing->m_pSnLauncheeContext);
      //
      //         pwindowing->m_pSnLauncheeContext = nullptr;
      //
      //      }

      //#endif // RASPBERRYPIOS

      windowing_output_debug_string("\nwindow::map_window END");

      return i;

   }


   int window::unmap_window(bool bWithdraw)
   {

      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      windowing_output_debug_string("\nwindow::unmap_window");

      //      display_lock displaylock(x11_display()->__x11_display());
      //
      //      int i;
      //
      //      if (bWithdraw)
      //      {
      //
      //         i = XWithdrawWindow(Display(), Window(), x11_display()->m_iScreen);
      //
      //      } else
      //      {
      //
      //         i = XUnmapWindow(Display(), Window());
      //
      //      }

      windowing_output_debug_string("\nwindow::unmap_window END");

      return 1;

   }


   //   oswindow_dataptra *window::s_pdataptra = nullptr;
   //
   //
   //   ::pointer< ::parallelization::mutex >window::s_pmutex = nullptr;


   //   int oswindow_find_message_only_window(::windowing::window *pimpl)
   //   {
   //
   //      if (pimpl == nullptr)
   //      {
   //
   //         return -1;
   //
   //      }
   //
   //      single_lock slOsWindow(window::s_pmutex, true);
   //
   //      for (int i = 0; i < ::window::s_pdataptra->get_count(); i++)
   //      {
   //
   //         if (::window::s_pdataptra->element_at(i)->m_bMessageOnlyWindow
   //             && ::window::s_pdataptra->element_at(i)->m_pwindow == pimpl)
   //         {
   //
   //            return i;
   //
   //         }
   //
   //      }
   //
   //      return -1;
   //
   //   }

   //   int oswindow_find(Display *Display(), Window window)
   //   {
   //
   //      single_lock slOsWindow(::window::s_pmutex, true);
   //
   //      for (int i = 0; i < ::window::s_pdataptra->get_count(); i++)
   //      {
   //         if (!::window::s_pdataptra->element_at(i)->m_bMessageOnlyWindow
   //             && ::window::s_pdataptra->element_at(i)->m_osdisplay->display() == Display()
   //             && ::window::s_pdataptra->element_at(i)->m_window == window)
   //         {
   //            return i;
   //         }
   //      }
   //
   //      return -1;
   //
   //   }

   //   int oswindow_find(Window window)
   //   {
   //
   //      single_lock slOsWindow(::window::s_pmutex, true);
   //
   //      for (int i = 0; i < ::window::s_pdataptra->get_count(); i++)
   //      {
   //         if (!::window::s_pdataptra->element_at(i)->m_bMessageOnlyWindow
   //             && ::window::s_pdataptra->element_at(i)->m_window == window)
   //         {
   //            return i;
   //         }
   //      }
   //
   //      return -1;
   //
   //   }

   //
   //   window *oswindow_get_message_only_window(::windowing::window *pinteraction)
   //   {
   //
   //      if (pinteraction == nullptr)
   //      {
   //
   //         return nullptr;
   //
   //      }
   //
   //      single_lock slOsWindow(::window::s_pmutex, true);
   //
   //      auto pFind = oswindow_find_message_only_window(pinteraction);
   //
   //      if (::is_set(pFind))
   //      {
   //
   //         return ::window::s_pdataptra->element_at(iFind);
   //
   //      }
   //
   //      ::window *pdata = ___new window();
   //
   //      pdata->m_bMessageOnlyWindow = true;
   //      pdata->m_window = None;
   //      pdata->m_pwindow = pinteraction;
   //      pdata->m_osdisplay = nullptr;
   //      pdata->m_parent = 0;
   //      pdata->m_pmq = pinteraction->puserinteraction->m_pthreadUserInteraction->get_mq();
   //
   //      ::window::s_pdataptra->add(pdata);
   //
   //      return pdata;
   //
   //   }

   //
   //   window *oswindow_defer_get(Display *Display(), Window window)
   //   {
   //
   //      single_lock slOsWindow(::window::s_pmutex, true);
   //
   //      auto pFind = oswindow_find(Display(), window);
   //
   //      if (::is_null(pFind))
   //      {
   //
   //         return nullptr;
   //
   //      }
   //
   //      return ::window::s_pdataptra->element_at(iFind);
   //
   //   }


   //   ::e_status
   //   window::initialize_x11_window(::windowing_gtk3::display * pdisplay, ::Window window, ::Visual * pvisual, int iDepth,
   //                                 int iScreen, Colormap colormap)
   //   {
   //
   //      //single_lock slOsWindow(::window::s_pmutex, true);
   //
   //      //      auto pFind = oswindow_find(Display(), window);
   //      //
   //      //      if (::is_set(pFind))
   //      //      {
   //      //
   //      //         return ::window::s_pdataptra->element_at(iFind);
   //      //
   //      //      }
   //      //
   //      //      ::window *pdata = ___new ::window();
   //
   //      m_bMessageOnlyWindow = false;
   //      //m_osdisplay = osdisplay_get(Display());
   //      m_pdisplay = pdisplay;
   //      m_window = window;
   //
   //      if (pvisual != nullptr)
   //      {
   //
   //         m_visual = *pvisual;
   //
   //      }
   //
   //      m_iDepth = iDepth;
   //      //m_iScreen = iScreen;
   //      //m_colormap = colormap;
   //      //m_parent = 0;
   //
   //      //::window::s_pdataptra->add(pdata);
   //
   //      x11_display()->m_windowmap[m_window] = this;
   //
   //      return ::success;
   //
   //   }
   //

   //void x11_on_start_session()
   //{

   //   Display * dpy = x11_get_display();
   //
   //   g_oswindowDesktop = oswindow_get(dpy, DefaultRootWindow(dpy));
   //
   //   g_oswindowDesktop->m_pwindow = nullptr;
   //
   //   XSelectInput(g_oswindowDesktop->Display(), g_oswindowDesktop->Window(), StructureNotifyMask);
   //
   //}

   //   Display * window::Display()
   //   {
   //
   //      return x11_display()->__x11_display();
   //
   //   }
   //
   //   Display * window::Display() const
   //   {
   //
   //      return x11_display()->__x11_display();
   //
   //   }
   //
   //
   //   int window::Screen()
   //   {
   //
   //      return x11_display()->Screen();
   //
   //   }
   //
   //
   //   int window::Screen() const
   //   {
   //
   //      return x11_display()->Screen();
   //
   //   }
   //
   //
   //   Window window::Window()
   //   {
   //
   //      return m_window;
   //
   //   }
   //
   //
   //   Window window::Window() const
   //   {
   //
   //      return m_window;
   //
   //   }
   //
   //
   //   Visual * window::Visual()
   //   {
   //
   //      return &m_visual;
   //
   //   }
   //
   //
   //   const Visual * window::Visual() const
   //   {
   //
   //      return &m_visual;
   //
   //   }

   //   window *oswindow_get(Window window)
   //   {
   //
   //      single_lock slOsWindow(::window::s_pmutex, true);
   //
   //      auto pFind = oswindow_find(window);
   //
   //      if (::is_null(pFind))
   //      {
   //
   //         return nullptr;
   //
   //      }
   //
   //      return ::window::s_pdataptra->element_at(iFind);
   //
   //   }


   bool window::bamf_set_icon()
   {

#ifdef GDK_WINDOWING_X11
      auto pathDesktopFile = node()->get_desktop_file_path(get_app());
      if (pathDesktopFile.has_character())
      {
         main_send([this, pathDesktopFile]()
         {
            auto pgdkwindow = gtk_widget_get_window(m_pgtkwidget);
            if (pgdkwindow && GDK_IS_X11_WINDOW(pgdkwindow))
               gdk_property_change(pgdkwindow,
                  gdk_atom_intern_static_string("_BAMF_DESKTOP_FILE"),
                  gdk_atom_intern_static_string("UTF8_STRING"), 8,
                  GDK_PROP_MODE_REPLACE,
                  reinterpret_cast<const guchar *>(pathDesktopFile.c_str()),
                  pathDesktopFile.length());
         });
      }
#endif

      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      //      auto psystem = system();
      //
      //      auto pnode = psystem->node();
      //
      //      auto papp = get_app();
      //
      //      ::file::path path = pnode->get_desktop_file_path(papp);
      //
      //      informationf("windowing_gtk3::interaction_impl::set_window_text");
      //
      //      //fflush(stdout);
      //
      //      display_lock displaylock(x11_display()->__x11_display());
      //
      //      Atom atomBamfDesktopFile = x11_display()->intern_atom("_BAMF_DESKTOP_FILE", False);
      //
      //      //Atom cardinal = x11_display()->intern_atom("STRING", False);
      //
      //      int status = XChangeProperty(
      //         Display(),
      //         Window(),
      //         atomBamfDesktopFile,
      //         XA_STRING,
      //         8,
      //         PropModeReplace,
      //         (const unsigned char *) (const_char_pointer )path,
      //         path.length());
      //
      //      informationf("windowing_gtk3::window::bamf_set_icon END");
      //
      //      //fflush(stdout);
      //
      //      if (status != 0)
      //      {
      //
      //         return false;
      //
      //      }

      return true;

   }


   //
   //   int window::x_change_property(Atom property, Atom type, int format, int mode, const unsigned char * data, int nelements)
   //   {
   //
   //      return XChangeProperty(Display(), Window(), property, type, format, mode, data, nelements);
   //
   //   }


   void window::set_icon(::windowing::icon *picon)
   {
      ::windowing::window::set_icon(picon);
      ::cast<::windowing_gtk3::icon> pgtkicon = picon;
      main_send([this, pgtkicon]()
      {
         if (m_pgtkwidget && pgtkicon)
            gtk_window_set_icon(GTK_WINDOW(m_pgtkwidget),
               static_cast<GdkPixbuf *>(pgtkicon->m_pGtkPixbuf));
      });
   }

   bool window::set_icon(::image::image* pimage)
   {

      // http://stackoverflow.com/questions/10699927/xlib-argb-window-icon
      // http://stackoverflow.com/users/432509/ideasman42
      //
      //#if 0
      //
      //      ::u32 buffer[] =
      //         {
      //         16, 16,
      //         4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 338034905, 3657433343, 0, 184483840, 234881279, 3053453567, 3221225727, 1879048447, 0, 0, 0, 0, 0, 0, 0, 1224737023, 3305111807, 3875537151,0, 0, 2063597823, 1291845887, 0, 67109119, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 50266112, 3422552319, 0, 0, 3070230783, 2063597823, 2986344703, 771752191, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3422552319, 0, 0, 3372220671, 1509949695, 704643327, 3355443455, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 0, 3422552319, 0, 134152192, 3187671295, 251658495, 0, 3439329535, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3422552319, 0, 0, 2332033279, 1342177535, 167772415, 3338666239, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 0, 3422552319, 0, 0, 436207871, 3322085628, 3456106751, 1375731967, 4278255360, 4026597120, 3758161664, 3489726208, 3204513536, 2952855296, 2684419840, 2399207168, 2130771712, 1845559040, 1593900800, 1308688128, 1040252672, 755040000, 486604544, 234946304, 4278255360, 4043374336, 3774938880, 3506503424, 3221290752, 2952855296, 2667642624, 2399207168, 2130771712, 1862336256, 1627453957, 1359017481, 1073805064, 788591627, 503379721, 218169088, 4278255360, 4043374336, 3758161664, 3506503424, 3221290752, 2952855296, 2684419840, 2415984384, 2130771712, 1862336256, 1577123584, 1308688128, 1040252672, 755040000, 486604544, 218169088, 4278190335, 4026532095, 3758096639, 3489661183, 3221225727, 2952790271, 2667577599, 2415919359, 2130706687, 1862271231, 1593835775, 1325400319, 1056964863, 771752191, 520093951, 234881279, 4278190335, 4026532095, 3758096639, 3489661183, 3221225727, 2952790271, 2667577599, 2415919359, 2130706687, 1862271231, 1593835775, 1325400319, 1056964863, 771752191, 503316735, 234881279, 4278190335, 4026532095, 3758096639, 3489661183, 3221225727, 2952790271, 2684354815, 2399142143, 2130706687, 1862271231, 1593835775, 1325400319, 1040187647, 771752191, 520093951, 234881279, 4294901760, 4043243520, 3774808064, 3506372608, 3221159936, 2952724480, 2684289024, 2399076352, 2147418112, 1862205440, 1593769984, 1308557312, 1040121856, 771686400, 503250944, 234815488, 4294901760, 4060020736, 3758030848, 3506372608, 3221159936, 2952724480, 2684289024, 2415853568, 2130640896, 1862205440, 1593769984, 1308557312, 1040121856, 771686400, 503250944, 234815488, 4294901760, 4043243520, 3774808064, 3489595392, 3237937152, 2952724480, 2684289024, 2415853568, 2147418112, 1862205440, 1593769984, 1325334528, 1056899072, 788463616, 503250944, 234815488,
      //         32, 32,
      //         4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 0, 0, 0, 0, 0, 0, 0, 0, 0, 268369920, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 1509949695, 3120562431, 4009754879, 4194304255, 3690987775, 2130706687, 83886335, 0, 50331903, 1694499071, 3170894079, 3992977663, 4211081471, 3657433343, 1879048447, 16777471, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3087007999, 2281701631, 1191182591, 1040187647, 2030043391, 4127195391, 2566914303, 0, 16777471, 3254780159, 2181038335, 1191182591, 973078783, 2030043391,4177527039, 2130706687, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 0, 0, 0, 0, 0, 2214592767, 4093640959, 0, 0, 0, 0, 0, 0, 0, 2298478847, 3909091583, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2214592767, 3607101695, 0, 0, 0, 0, 0, 0, 0, 1946157311, 4093640959, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 0, 0, 536871167, 1191182591, 2281701631,3019899135, 637534463, 0, 0, 0, 100597760, 251592704, 33488896, 0, 3321889023, 2919235839, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2550137087, 4278190335, 4278190335, 3405775103, 570425599, 0, 0, 0, 0, 0, 0, 2046820607, 4043309311, 620757247, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 33488896, 0, 0, 218104063, 1291845887, 3841982719, 3388997887, 0, 0, 0, 0, 0, 1996488959, 4093640959, 1073742079, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1761607935, 4278190335, 150995199, 0, 0, 67109119, 2550137087, 3909091583, 889192703, 0, 0, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 0, 0, 0, 0, 0, 2181038335, 3925868799, 0, 0, 218104063, 3070230783, 3623878911, 570425599, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 805306623, 3288334591, 1795162367, 1040187647, 1023410431, 2231369983, 4211081471, 1694499071, 0, 369099007, 3456106751, 3825205503, 1174405375, 872415487, 872415487, 872415487, 872415487, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4293984270, 2046951677, 3422552319, 4110418175, 4177527039, 3405775103, 1409286399, 0, 0, 1409286399, 4278190335, 4278190335, 4278190335, 4278190335, 4278190335, 4278190335, 4278190335, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760,4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4278255360, 4144037632, 4009819904, 3875602176, 3741384448, 3607166720, 3472948992, 3338731264, 3204513536, 3053518592, 2936078080, 2801860352, 2650865408, 2516647680, 2382429952, 2264989440, 2113994496, 1996553984, 1862336256, 1728118528, 1577123584, 1459683072, 1325465344, 1191247616, 1040252672, 922812160, 771817216, 637599488, 503381760, 385941248, 234946304, 100728576, 4278255360, 4144037632, 4009819904, 3875602176, 3724607232, 3607166720, 3472948992, 3338731264, 3204513536, 3070295808, 2936078080, 2801860352, 2667642624, 2516647680, 2399207168, 2264989440, 2130771712, 1996553984, 1845559040, 1728118528, 1593900800, 1459683072, 1308688128, 1191247616, 1057029888, 922812160, 788594432, 637599488, 503381760, 369164032, 234946304, 117505792, 4278255360, 4144037632, 4009819904, 3875602176, 3741384448, 3607166720, 3472948992, 3338731264, 3204513536, 3053518592, 2919300864, 2801860352, 2650865408, 2533424896, 2399207168, 2264989440, 2113994496, 1996553984, 1862336256, 1728118528,1593900800, 1459683072, 1325465344, 1191247616, 1040252672, 906034944, 771817216, 654376704, 503381760, 369164032, 234946304, 117505792, 4278255360, 4144037632, 4009819904, 3858824960, 3741384448, 3607166720, 3472948992, 3338731264, 3204513536, 3070295808, 2936078080, 2801860352, 2667642624, 2533424896, 2382429952, 2264989440, 2130771712, 1979776768, 1862336256, 1728118528, 1577123584, 1442905856, 1325465344, 1191247616, 1040252672, 922812160, 771817216, 637599488, 503381760, 369164032, 234946304, 100728576, 4278255360, 4144037632, 4009819904, 3875602176, 3741384448, 3607166720, 3472948992, 3338731264, 3204513536, 3070295808, 2919300864, 2801860352, 2667642624, 2533424896, 2399207168, 2264989440, 2113994496, 1996553984, 1862336256, 1728118528, 1593900800, 1442905856, 1342241795, 1174470400, 1057029888, 906034944, 788594432, 654376704, 503381760, 385941248, 251723520, 100728576, 4278190335, 4160749823, 4026532095, 3892314367, 3741319423, 3623878911, 3472883967, 3338666239, 3221225727, 3070230783, 2952790271, 2818572543, 2667577599, 2533359871, 2399142143, 2264924415, 2147483903, 1996488959, 1862271231, 1728053503, 1593835775, 1459618047, 1325400319, 1191182591, 1056964863, 922747135, 788529407, 654311679, 520093951,385876223, 251658495, 117440767, 4278190335, 4160749823, 4026532095, 3892314367, 3741319423, 3623878911, 3489661183, 3355443455, 3221225727, 3087007999, 2936013055, 2801795327, 2667577599, 2533359871, 2399142143, 2281701631, 2130706687, 1996488959, 1862271231, 1728053503, 1593835775,1459618047, 1325400319, 1191182591, 1056964863, 922747135, 788529407, 654311679, 520093951, 385876223, 234881279, 100663551, 4278190335, 4160749823, 4026532095, 3892314367, 3758096639, 3623878911, 3489661183, 3355443455, 3221225727, 3087007999, 2936013055, 2801795327, 2667577599, 2550137087, 2415919359, 2264924415, 2130706687, 1996488959, 1862271231, 1728053503, 1593835775, 1459618047, 1325400319, 1191182591, 1056964863, 922747135, 788529407, 654311679, 503316735, 369099007, 251658495, 100663551, 4278190335, 4160749823, 4026532095, 3892314367, 3758096639, 3623878911, 3489661183, 3355443455, 3204448511, 3087007999, 2936013055, 2818572543, 2667577599, 2533359871, 2399142143, 2264924415, 2130706687, 1996488959, 1879048447, 1728053503, 1593835775, 1459618047, 1325400319, 1191182591, 1056964863, 922747135, 788529407, 654311679, 520093951, 385876223, 251658495, 117440767, 4278190335, 4160749823, 4026532095, 3892314367, 3758096639, 3623878911, 3489661183, 3355443455, 3221225727, 3087007999, 2952790271, 2818572543, 2667577599, 2533359871, 2399142143, 2264924415, 2147483903, 2013266175, 1862271231, 1744830719, 1610612991, 1476395263, 1342177535, 1191182591, 1056964863, 922747135, 788529407, 654311679, 520093951, 385876223, 251658495, 100663551, 4294901760, 4160684032, 4026466304, 3909025792, 3774808064, 3623813120, 3489595392, 3355377664, 3237937152, 3103719424, 2952724480, 2818506752, 2684289024, 2550071296, 2415853568, 2281635840, 2147418112, 2013200384, 1878982656, 1744764928, 1593769984, 1476329472,1325334528, 1207894016, 1056899072, 939458560, 788463616, 654245888, 520028160, 385810432, 251592704, 117374976, 4294901760, 4177461248, 4043243520, 3909025792, 3774808064, 3640590336, 3506372608, 3355377664, 3221159936, 3086942208, 2952724480, 2818506752, 2701066240, 2550071296, 2415853568, 2281635840, 2147418112, 2013200384, 1878982656, 1727987712, 1610547200, 1476329472, 1325334528, 1191116800, 1073676288, 922681344, 788463616, 654245888, 520028160, 385810432, 251592704, 100597760, 4294901760, 4177461248, 4043243520, 3909025792, 3774808064, 3640590336, 3489595392, 3372154880, 3237937152, 3103719424, 2952724480, 2818506752, 2700935170, 2550071296, 2415853568, 2281635840, 2147418112, 2013200384, 1878982656, 1744764928, 1610547200, 1459552256, 1342111744, 1191116800, 1056899072, 922681344, 788463616, 671023104, 520028160, 385810432, 251592704, 100597760, 4294901760, 4177461248, 4043243520, 3909025792, 3774808064, 3640590336, 3489595392, 3372154880, 3237937152, 3086942208, 2969501696, 2818506752, 2684289024, 2550071296, 2432630784, 2281635840, 2147418112, 2013200384, 1862205440, 1744764928, 1610547200, 1476329472, 1342111744, 1191116800, 1056899072, 922681344, 788463616, 654245888, 520028160, 385810432, 251592704, 117374976, 4294901760, 4177461248, 4043243520, 3909025792, 3774808064, 3623813120, 3506372608, 3372154880, 3237937152, 3103719424, 2952724480, 2835283968, 2684289024, 2550071296, 2432630784, 2281635840, 2147418112, 2046492676, 1862205440, 1744764928, 1610547200, 1476329472, 1342111744,1207894016, 1056899072, 939458560, 788463616, 654245888, 536281096, 385810432, 251592704, 134152192,
      //         };
      //
      //      display_lock displaylock(x11_display()->__x11_display());
      //
      //      int iScreen = DefaultScreen(d);
      //
      //      Atom net_wm_icon = x11_display()->intern_atom("_NET_WM_ICON", False);
      //
      //      Atom cardinal = x11_display()->intern_atom("CARDINAL", False);
      //
      //      int length = 2 + 16 * 16 + 2 + 32 * 32;
      //
      //      int status = XChangeProperty(Display(), w->Window(), net_wm_icon, cardinal, 32, PropModeReplace, (const unsigned char*) buffer, length);
      //
      //      if(status != 0)
      //      {
      //
      //         return false;
      //
      //      }
      //
      //#elif 1
      //
      //      auto image1 = image()->create_image({32, 32});
      //
      //      if (image1.nok())
      //      {
      //
      //         return false;
      //
      //      }
      //
      //      pdraw2dgraphicsImage1->set_interpolation_mode(::draw2d::e_interpolation_mode_high_quality_bicubic);
      //
      //      {
      //
      //         ::image::image_source imagesource(pdraw2dgraphicsImage, pimage->rectangle());
      //
      //         f64_rectangle rectangle(pimage1->rectangle());
      //
      //         ::image::image_drawing_options imagedrawingoptions(rectangle);
      //
      //         ::image::image_drawing imagedrawing(imagedrawingoptions, imagesource);
      //
      //         //getfileimage.m_iImage = m_pimagelist[16]->set(getfileimage.m_iImage, imagedrawing);
      //
      //         pdraw2dgraphicsImage1->draw(imagedrawing);
      //
      //      }
      //
      //      memory m(m_pwindow->puserinteraction->get_app());
      //
      //      int length = 2 + pimage1->area();
      //
      //      m.set_size(length * 4);
      //
      //      ::u32 * pcr = (::u32 *) m.data();
      //
      //      pcr[0] = pimage1->width();
      //
      //      pcr[1] = pimage1->height();
      //
      //      int c = pimage1->area();
      //
      //      for (int i = 0; i < c; i++)
      //      {
      //
      //         pcr[i + 2] = pimage1->image32()[i].m_u32;
      //
      //      }
      //
      //      windowing_output_debug_string("\nwindow::set_icon");
      //
      //      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
      //
      //      display_lock displaylock(x11_display()->__x11_display());
      //
      //      Atom net_wm_icon = x11_display()->intern_atom("_NET_WM_ICON", False);
      //
      //      Atom cardinal = x11_display()->intern_atom("CARDINAL", False);
      //
      //      int status = x_change_property(net_wm_icon, cardinal, 32, PropModeReplace, (const unsigned char *) pcr, length);
      //
      //      if (status == BadAlloc)
      //      {
      //
      //
      //      } else if (status != 0)
      //      {
      //
      //         return false;
      //
      //      }
      //
      //      windowing_output_debug_string("\nwindow::set_icon END");
      //
      //      fflush(stdout);
      //
      //#else
      //
      //      image d1(w->m_pwindow->puserinteraction->create_new, this);
      //
      //      if(!d1->create(24, 24))
      //      {
      //
      //         return false;
      //
      //      }
      //
      //      d1->get_graphics()->set_interpolation_mode(e_interpolation_mode_high_quality_bicubic);
      //
      //      d1->get_graphics()->StretchBlt(0, 0, d1.width(), d1.height(), point->get_graphics(), 0, 0, point.width(), point.height());
      //
      //      image d2(w->m_pwindow->puserinteraction->create_new, this);
      //
      //      if(!d2->create(54, 54))
      //      {
      //
      //         return false;
      //
      //      }
      //
      //      d2->get_graphics()->set_interpolation_mode(e_interpolation_mode_high_quality_bicubic);
      //
      //      d2->get_graphics()->StretchBlt(0, 0, d2.width(), d2.height(), point->get_graphics(), 0, 0, point.width(), point.height());
      //
      //      memory m(w->m_pwindow->puserinteraction->get_context_application());
      //
      //      int length = 2 + d1->area() + 2 + d2->area();
      //
      //      m.set_size(length * 4);
      //
      //      ::u32 * pcr = (::u32 *) m.get_data();
      //
      //      pcr[0] = d1.width();
      //
      //      pcr[1] = d1.height();
      //
      //      int c = d1->area();
      //
      //      for(int i = 0; i < c; i++)
      //      {
      //
      //         pcr[i+2] = d1->m_pcolorref[i];
      //
      //      }
      //
      //      memsize o;
      //
      //      o = 2 + d1->area();
      //
      //      pcr[o] = d2.width();
      //
      //      pcr[o+1] = d2.height();
      //
      //      c = d2->area();
      //
      //      for(int i = 0; i < c; i++)
      //      {
      //
      //         pcr[i+o+2] = d2->m_pcolorref[i];
      //
      //      }
      //
      //      Display *display = w->display();
      //
      //      Atom net_wm_icon = XInternAtom(display, "_NET_WM_ICON", False);
      //
      //      Atom cardinal = XInternAtom(display, "CARDINAL", False);
      //
      //      int status = XChangeProperty(display, w->Window(), net_wm_icon, cardinal, 32, PropModeReplace, (const unsigned char*) pcr, length);
      //
      //      if(status != 0)
      //      {
      //
      //         //file_put_contents("/home/camilo/window.txt", as_string((int)w->Window()));
      //         return false;
      //
      //      }
      //#endif
      return true;

   }


   int window::store_name(const_char_pointer psz)
   {

      windowing_output_debug_string("\nwindow::store_name");

      //      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
      //
      //      display_lock displaylock(x11_display()->__x11_display());
      //
      //      int i = XStoreName(Display(), Window(), psz);
      //
      //      windowing_output_debug_string("\nwindow::store_name END");

      return 0;

   }


   int window::select_input(int iInput)
   {

      windowing_output_debug_string("\nwindow::select_input");

      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      //      display_lock displaylock(x11_display()->__x11_display());
      //
      //      int i = XSelectInput(Display(), Window(), iInput);
      //
      //      windowing_output_debug_string("\nwindow::select_input END");

      return 0;

   }


   int window::select_all_input()
   {

      windowing_output_debug_string("\nwindow::select_all_input");

      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      //      display_lock displaylock(x11_display()->__x11_display());
      //
      //      int i = select_input(ExposureMask | ButtonPressMask);
      //
      //      windowing_output_debug_string("\nwindow::select_all_input");

      return 0;

   }


   void window::post_nc_destroy()
   {

      if (!::is_null(this) && ::is_set(system()->m_pacmewindowing))
      {

         ::cast<::windowing_gtk3::windowing> pgtk3windowing = system()->m_pacmewindowing;

         if (::is_set(pgtk3windowing))
         {

            pgtk3windowing->erase_window(this);

         }

      }

   }


   void window::set_user_interaction(::windowing::window* pimpl)
   {

      //      single_lock sl(ms_pmutex, true);
      //
      //      if (::is_null(this))
      //      {
      //
      //         throw ::exception(::exception("error, m_pdata cannot be nullptr to ::oswindow::set_user_interaction"));
      //
      //      }

      //<<<<<<< Updated upstream
      //<<<<<<< Updated upstream
      ///m_pwindow = pimpl;

      m_htask = system()->acme_windowing()->m_htask;

      m_pmessagequeue = m_puserthread->get_message_queue();
      //=======
      //=======
      //>>>>>>> Stashed changes
      //m_pwindow = pimpl;

      //m_htask = system()->acme_windowing()->m_htask;

      //m_pmessagequeue = puserinteraction->m_pthreadUserInteraction->get_message_queue();
      //>>>>>>> Stashed changes

      //oswindow_assign(this, pimpl);

   }


   //   bool window::is_child(::::acme::windowing::window * pacmewindowingwindow)
   //   {
   //
   //      if (oswindow == nullptr || oswindow->m_pwindow == nullptr ||
   //          oswindow->m_pwindow->puserinteraction == nullptr)
   //      {
   //
   //         return false;
   //
   //      }
   //
   //      if (m_pwindow == nullptr || m_pwindow->puserinteraction == nullptr)
   //      {
   //
   //         return false;
   //
   //      }
   //
   //      return m_pwindow->puserinteraction->is_child(oswindow->m_pwindow->puserinteraction);
   //
   //   }
   //
   //
   //   ::windowing::window * window::get_parent() const
   //   {
   //
   //      return nullptr;
   //
   //   }


   //   //virtual ::Window get_parent_handle();
   //   oswindow window::get_parent_oswindow() const
   //   {
   //
   //      return nullptr;
   //
   //   }


   //   ::i32_point window::get_mouse_cursor_host_position()
   //   {
   //
   //      return m_pointCursor;
   //
   //   }
   //
   //
   //   ::i32_point window::get_mouse_cursor_absolute_position()
   //   {
   //
   //      return m_pointCursorHost;
   //
   //   }


   ::windowing_gtk3::windowing* window::gtk3_windowing()
   {

      auto pwindowing = system()->acme_windowing();

      return dynamic_cast<::windowing_gtk3::windowing *>(pwindowing);

   }


   ::windowing_gtk3::display* window::gtk3_display()
   {

      auto pwindowing = system()->acme_windowing();

      return dynamic_cast<::windowing_gtk3::display *>(pwindowing->acme_display());

   }

   //~ ::i32_rectangle window::get_window_rectangle()
   //~ {


   //~ GdkWindow * pgdkwindow = gtk_widget_get_window(m_pgtkwidget);

   //~ if(!pgdkwindow)
   //~ {
   //~ return ::windowing::window::get_window_rectangle();

   //~ }

   //~ GdkDisplay * pgdkdisplay = gdk_window_get_display(pgdkwindow);

       //~ GdkMonitor * pgdkmonitor =
           //~ gdk_display_get_monitor_at_window(pgdkdisplay, pgdkwindow);

       //~ if(!pgdkmonitor)
       //~ {
       //~ return ::windowing::window::get_window_rectangle();
       //~ }
           //~ GdkRectangle geometry;
           //~ gdk_monitor_get_geometry(pgdkmonitor, &geometry);


        //~ return ::i32_rectangle_dimension(
        //~ geometry.x,
        //~ geometry.y,
        //~ geometry.width,
        //~ geometry.height
        //~ );
           //~ //int width  = geometry.width;
           //~ //int height = geometry.height;

           //~ //g_print("Monitor resolution: %dx%d\n", width, height);
//~ //       }


   //~ }


::i32_rectangle window::get_window_rectangle()
{
    GtkWidget * pgtkwidget = m_pgtkwidget;
    if (!pgtkwidget)
    {
        return ::windowing::window::get_window_rectangle();
    }

    GdkWindow * pgdkwindow = gtk_widget_get_window(pgtkwidget);
    if (!pgdkwindow)
    {
        return ::windowing::window::get_window_rectangle();
    }

    // Get the window's root coordinates (x, y) and its dimensions (width, height)
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;

    gdk_window_get_origin(pgdkwindow, &x, &y);
    width = gdk_window_get_width(pgdkwindow);
    height = gdk_window_get_height(pgdkwindow);

    return ::i32_rectangle_dimension(
        x,
        y,
        width,
        height
    );
}

   //   ::Window window::get_parent_handle()
   //   {
   //
   //      //single_lock slOsWindow(s_pmutex, true);
   //
   //      //if (::is_null(this))
   //        // return 0;
   //
   //      return m_parent;
   //
   //   }


   //   oswindow window::get_parent()
   //   {
   //
   //      if (::is_null(this))
   //      {
   //
   //         return nullptr;
   //
   //      }
   //
   //      return nullptr;
   //
   //   }


   void window::set_parent(::windowing::window* pwindowNewParent)
   {

      if (::is_null(this))
      {

         throw ::exception(error_failed);

      }

      if (::is_null(pwindowNewParent))
      {

         throw ::exception(error_failed);

      }

      auto pwindowx11NewParent = dynamic_cast<::windowing_gtk3::window *>(pwindowNewParent);

      if (::is_null(pwindowx11NewParent))
      {

         throw ::exception(error_null_pointer);

      }

      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      //      display_lock displaylock(x11_display()->__x11_display());
      //
      //      XReparentWindow(Display(), Window(), pwindowx11NewParent->Window(), 0, 0);

      //return ::success;

   }


   void window::full_screen(const ::i32_rectangle& rectangle)
   {

      ::i32_rectangle rBest;

      int iMonitor = gtk3_display()->get_best_monitor(&rBest, rectangle);

      windowing_output_debug_string("::window::full_screen 1");

      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      //      display_lock displaylock(x11_display()->__x11_display());
      //
      ////      if (x11_display()->is_null())
      ////      {
      ////
      ////         windowing_output_debug_string("::window::full_screen 1.1");
      ////
      ////         return;
      ////
      ////      }
      //
      //      XWindowAttributes attr;
      //
      //      if (!XGetWindowAttributes(Display(), Window(), &attr))
      //      {
      //
      //         windowing_output_debug_string("::window::full_screen 1.2");
      //
      //         fflush(stdout);
      //
      //         throw ::exception(error_failed);
      //
      //      }
      //
      //      ::i32_rectangle rWindow;
      //
      //      rWindow.left = attr.x;
      //      rWindow.top = attr.y;
      //      rWindow.right = attr.x + attr.width;
      //      rWindow.bottom = attr.y + attr.height;
      //
      //      if (rBest != rWindow)
      //      {
      //
      //         m_pwindow->puserinteraction->place(rBest);
      //
      //         XMoveResizeWindow(Display(), Window(), rBest.left, rBest.top, rBest.width(), rBest.height());
      //
      //      }
      //
      //      if (attr.map_state == IsViewable)
      //      {
      //
      //         _mapped_net_state_unlocked(true, Screen(),
      //                                    x11_display()->intern_atom(::x11::e_atom_net_wm_state_fullscreen, false), 0);
      //
      //      } else
      //      {
      //
      //         unmapped_net_state_raw(x11_display()->intern_atom(::x11::e_atom_net_wm_state_fullscreen, false), 0);
      //
      //         XMapWindow(Display(), Window());
      //
      //      }
      //
      //      windowing_output_debug_string("::window::full_screen 2");
      //
      //      ::fflush(stdout);
      //
      //      //return ::success;

   }


   void window::exit_iconify()
   {

      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      //      display_lock displaylock(x11_display()->__x11_display());
      //
      //      XWindowAttributes attr;
      //
      //      if (!XGetWindowAttributes(Display(), Window(), &attr))
      //      {
      //
      //         windowing_output_debug_string("::window::exit_full_screen 1.2");
      //
      //         fflush(stdout);
      //
      //         throw ::exception(error_failed);
      //
      //      }
      //
      //      if (attr.map_state == IsViewable)
      //      {
      //
      //         _mapped_net_state_unlocked(false, Screen(),
      //                                    x11_display()->intern_atom(::x11::e_atom_net_wm_state_hidden, false), 0);
      //
      //      }
      //
      //      //return ::success;

   }


   void window::exit_full_screen()
   {

      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      //      display_lock displaylock(x11_display()->__x11_display());
      //
      //      XWindowAttributes attr;
      //
      //      if (!XGetWindowAttributes(Display(), Window(), &attr))
      //      {
      //
      //         windowing_output_debug_string("::window::exit_full_screen 1.2");
      //
      //         fflush(stdout);
      //
      //         throw ::exception(error_failed);
      //
      //      }
      //
      //      if (attr.map_state == IsViewable)
      //      {
      //
      //         _mapped_net_state_unlocked(false, Screen(), x11_display()->intern_atom("_NET_WM_STATE_FULLSCREEN", false), 0);
      //
      //      }
      //
      //      //return ::success;

   }


   void window::exit_zoomed()
   {

      //      synchronous_lock sl(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
      //
      //      display_lock displaylock(x11_display()->__x11_display());
      //
      //      XWindowAttributes attr;
      //
      //      if (!XGetWindowAttributes(Display(), Window(), &attr))
      //      {
      //
      //         windowing_output_debug_string("::window::exit_zoomed 1.2");
      //
      //         fflush(stdout);
      //
      //         throw ::exception(error_failed);
      //
      //      }
      //
      //      if (attr.map_state == IsViewable)
      //      {
      //
      //         mapped_net_state_raw(false, Screen(),
      //                              x11_display()->intern_atom(::x11::e_atom_net_wm_state_maximized_horz, false),
      //                              x11_display()->intern_atom(::x11::e_atom_net_wm_state_maximized_penn, false));
      //
      //      }

      //return success;

   }


   //   iptr window::get_window_long_ptr(int nIndex)
   //   {
   //
   //      return m_pwindow->get_window_long_ptr(nIndex);
   //
   //   }


   //   iptr window::set_window_long_ptr(int nIndex, iptr i)
   //   {
   //
   //      return m_pwindow->set_window_long_ptr(nIndex, i);
   //
   //      //iptr iOld = m_plongmap->operator[](nIndex);
   //
   //      //   if(nIndex == GWL_EXSTYLE)
   //      //   {
   //      //
   //      //      if(is_different((l & WS_EX_TOOLWINDOW), (m_plongmap->operator[](nIndex) & WS_EX_TOOLWINDOW)))
   //      //      {
   //      //
   //      //         wm_toolwindow(this, (l & WS_EX_TOOLWINDOW) != 0);
   //      //
   //      //      }
   //      //
   //      //   }
   //
   //      //m_plongmap->operator[](nIndex) = i;
   //
   //      //return iOld;
   //
   //   }


   bool window::client_to_screen(::i32_point* ppoint)
   {

      return true;

   }


   bool window::screen_to_client(::i32_point* ppoint)
   {

      return true;

   }



   bool window::is_iconic()
   {


      return false;

   }


   bool window::is_window_visible()
   {

      windowing_output_debug_string("::window::is_window_visible 1");

      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      return m_bGtkWindowMapped;
    
   }


   bool window::_is_window_visible_unlocked()
   {

      //      windowing_output_debug_string("::window::is_window_visible 1");
      //
      //      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
      //
      //      display_lock displaylock(x11_display()->__x11_display());
      //
      //      if (x11_display()->is_null())
      //      {
      //
      //         windowing_output_debug_string("::window::is_window_visible 1.1");
      //
      //         return false;
      //
      //      }

      //      XWindowAttributes attr;
      //
      //      if (!XGetWindowAttributes(Display(), Window(), &attr))
      //      {
      //
      //         windowing_output_debug_string("::window::is_window_visible 1.2");
      //
      //         return false;
      //
      //      }
      //
      //      windowing_output_debug_string("::window::is_window_visible 2");
      //
      //      return attr.map_state == IsViewable;

      return true;

   }


   void window::show_task(bool bShowTask)
   {


   }


   bool window::is_destroying()
   {

      if (::is_null(this))
      {

         return true;

      }

      ::cast<::user::interaction> puserinteraction = m_pacmeuserinteraction;

      if (puserinteraction == nullptr)
      {

         return true;

      }

      if (!puserinteraction->m_bUserElementOk)
      {

         return true;

      }

      return false;

   }


#undef SET_WINDOW_POS_LOG


   //   bool window::set_window_pos(class ::zorder zorder, int x, int y, int cx, int cy, ::u32 nFlags)
   //   {
   //
   //      bool bOk = false;
   //
   //
   //                  bOk = _set_window_pos(zorder, x, y, cx, cy, nFlags);
   //
   //               });
   //
   //      return bOk;
   //
   //   }


   ::e_status window::set_window_icon(const ::file::path& path)
   {


      //      Atom net_wm_icon = x11_display()->intern_atom("_BAMF_DESKTOP_FILE", False);
      //
      //      Atom cardinal = x11_display()->intern_atom("STRING", False);
      //
      //      int ixa = XA_STRING;
      //
      //      int status = XChangeProperty(
      //         Display(),
      //         Window(),
      //         net_wm_icon,
      //         ixa,
      //         8,
      //         PropModeReplace,
      //         (const unsigned char *) (const_char_pointer )path,
      //         path.length());
      //
      //      informationf("----> freebsd::interaction_impl::bamf_set_icon END");
      //
      //      fflush(stdout);
      //
      //      if (status != 0)
      //      {
      //
      //         return ::error_failed;
      //
      //      }
      //
      return ::success;

   }


   void window::set_mouse_capture()
   {

      ::gtk3::acme::windowing::window::set_mouse_capture();

   }


   void window::release_mouse_capture()
   {

      ::gtk3::acme::windowing::window::release_mouse_capture();

   }


   //   void oswindow_data::wm_full_screen(const ::i32_rectangle & rectangle)
   //   {
   //
   //      ::i32_rectangle rBest;
   //
   //      int iMonitor = best_xinerama_monitor(m_pwindow->puserinteraction, rectangle, rBest);
   //
   //      windowing_output_debug_string("::oswindow_data::full_screen 1");
   //
   //      xdisplay d(display());
   //
   //      if(d.is_null())
   //      {
   //
   //         windowing_output_debug_string("::oswindow_data::full_screen 1.1");
   //
   //         return;
   //
   //      }
   //
   //      XWindowAttributes attr;
   //
   //      if(!XGetWindowAttributes(display(), window(), &attr))
   //      {
   //
   //         windowing_output_debug_string("::oswindow_data::full_screen 1.2");
   //
   //         fflush(stdout);
   //
   //         return;
   //
   //      }
   //
   //      ::i32_rectangle rWindow;
   //
   //      rWindow.left      = attr.x;
   //      rWindow.top       = attr.y;
   //      rWindow.right     = attr.x    + attr.width;
   //      rWindow.bottom    = attr.y    + attr.height;
   //
   //      if(rBest != rWindow)
   //      {
   //
   //         m_pwindow->puserinteraction->place(rBest);
   //
   //         XMoveResizeWindow(d, m_window, rBest.left, rBest.top, rBest.width(), rBest.height());
   //
   //      }
   //
   //      if(attr.map_state == IsViewable)
   //      {
   //
   //         mapped_net_state_raw(true, d, window(), m_iScreen, intern_atom(net_wm_state_fullscreen, false), 0);
   //
   //      }
   //      else
   //      {
   //
   //         unmapped_net_state_raw(d, window(), intern_atom(net_wm_state_fullscreen, false), 0);
   //
   //         XMapWindow(display(), window());
   //
   //      }
   //
   //      windowing_output_debug_string("::oswindow_data::full_screen 2");
   //
   //      ::fflush(stdout);
   //
   //   }
   //


   //   ::e_status window::x11_post_message(MESSAGE & msg)
   //   {
   //
   //      try
   //      {
   //
   //         if (msg.oswindow == nullptr)
   //         {
   //
   //            auto pcontext = m_papplication;
   //
   //            pcontext->post_message(msg.id(), msg.wParam, msg.lParam);
   //
   //         } else
   //         {
   //
   //            if (msg.oswindow != nullptr && msg.oswindow->m_pwindow != nullptr &&
   //                msg.oswindow->m_pwindow->puserinteraction != nullptr)
   //            {
   //
   //               ::user::interaction * pinteraction = msg.oswindow->m_pwindow->puserinteraction;
   //
   //               pinteraction->post_message(msg.id(), msg.wParam, msg.lParam);
   //
   //            }
   //
   //         }
   //
   //      }
   //      catch (...)
   //      {
   //
   //      }
   //
   //      return ::success;
   //
   //   }
   //
   //
   //   ::e_status window::post_ui_message(const MESSAGE & message)
   //   {
   //
   //      ::::acme::windowing::window * pacmewindowingwindow = message.oswindow;
   //
   //      ASSERT(oswindow != nullptr);
   //
   //      ::user::interaction * pinteraction = oswindow->m_pwindow->puserinteraction;
   //
   //      ::thread * pthread = nullptr;
   //
   //      if (::is_set(pinteraction))
   //      {
   //
   //         pthread = pinteraction->m_pthreadUserInteraction;
   //
   //      }
   //
   //      if (::is_null(pthread))
   //      {
   //
   //         return ::error_failed;
   //
   //      }
   //
   //      auto pmessagequeue = pthread->m_pmessagequeue.get();
   //
   //      if (pmessagequeue == nullptr)
   //      {
   //
   //         if (message.m_emessage == e_message_quit)
   //         {
   //
   //            return ::error_failed;
   //
   //         }
   //
   //         pmessagequeue = pthread->aaa_get_message_queue();
   //
   //      }
   //
   //      if (pmessagequeue == nullptr)
   //      {
   //
   //         return error_failed;
   //
   //      }
   //
   //      synchronous_lock ml(pmessagequeue->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
   //
   //      if (message.m_emessage == e_message_quit)
   //      {
   //
   //         informationf("e_message_quit thread");
   //
   //      }
   //
   //      if (message.m_emessage == e_message_left_button_down)
   //      {
   //
   //         informationf("post_ui_message::e_message_left_button_down\n");
   //
   //      } else if (message.m_emessage == e_message_left_button_up)
   //      {
   //
   //         informationf("post_ui_message::e_message_left_button_up\n");
   //
   //      }
   //
   //      pmessagequeue->m_messagea.add(message);
   //
   //      pmessagequeue->m_happeningNewMessage.set_happening();
   //
   //      return ::success;
   //
   //   }
   //
   //
   //   ::e_status window::mq_remove_window_from_all_queues()
   //   {
   //
   //      ::user::interaction * pinteraction = m_pwindow->puserinteraction;
   //
   //      if (pinteraction == nullptr)
   //      {
   //
   //         return error_failed;
   //
   //      }
   //
   //      if (pinteraction->get_app() == nullptr)
   //      {
   //
   //         return error_failed;
   //
   //      }
   //
   //      itask idthread = pinteraction->get_app()->get_itask();
   //
   //      message_queue * pmq = aaa_get_message_queue(idthread, false);
   //
   //      if (pmq == nullptr)
   //      {
   //
   //         return error_failed;
   //
   //      }
   //
   //      synchronous_lock ml(pmq->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
   //
   //      pmq->m_messagea.predicate_erase([this](MESSAGE & item)
   //                                      {
   //
   //                                         return item.oswindow == this;
   //
   //                                      });
   //
   //      return ::success;
   //
   //   }


   bool window::set_window_position(const class ::zorder& zorder, int x, int y, int cx, int cy,
                                    const ::user::activation& useractivation, bool bNoZorder, bool bNoMove,
                                    bool bNoSize,
                                    ::e_display edisplay)
   {

      synchronous_lock sl(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      //display_lock displaylock(x11_display()->__x11_display());

      information() << "windowing_gtk3 window::set_window_position ";

      return _set_window_position_unlocked(zorder, x, y, cx, cy, useractivation, bNoZorder, bNoMove, bNoSize,
                                           edisplay);

   }


   bool window::_set_window_position_unlocked(const class ::zorder& zorder, int x, int y, int cx, int cy,
                                              const ::user::activation& useractivation, bool bNoZorder, bool bNoMove,
                                              bool bNoSize, ::e_display edisplay)
   {

      _strict_set_window_position_unlocked(x, y, cx, cy, bNoMove, bNoSize);

      if (edisplay == ::e_display_zoomed)
      {

         if (!is_window_zoomed())
         {

            window_maximize();

         }

      }
      else if (edisplay == ::e_display_iconic)
      {

         //if(!is_iconic())
         //{

         window_minimize();

         //}

      }
      else if (!::is_screen_visible(edisplay))
      {

         if (is_window_visible())
         {

            _hide_window();

         }

      }
      else if (::is_screen_visible(edisplay))
      {

         if (!is_window_visible())
         {

            _show_window();

            if (useractivation.m_eactivation & ::user::e_activation_set_foreground)
            {

               set_foreground_window(useractivation.m_pactivationtoken);

            }

         }

      }

      return true;

   }


   //   bool window::_set_window_position_unlocked(const class ::zorder & zorder, int x, int y, int cx, int cy,
   //                                              const ::user::e_activation & useractivation, bool bNoZorder, bool bNoMove,
   //                                              bool bNoSize, bool bShow, bool bHide)
   //   {
   //
   //      windowing_output_debug_string("::window::set_window_pos 1");
   //
   //      XWindowAttributes attrs = {};
   //
   //      if (!XGetWindowAttributes(Display(), Window(), &attrs))
   //      {
   //
   //         windowing_output_debug_string("::window::set_window_pos 1.1 xgetwindowattr failed");
   //
   //         return false;
   //
   //      }
   //
   //      if (bShow)
   //      {
   //
   //         if (attrs.map_state == IsUnmapped)
   //         {
   //
   //            windowing_output_debug_string("::window::set_window_pos Mapping Window 1.2");
   //
   //            XMapWindow(Display(), Window());
   //
   //         }
   //
   //         if (!XGetWindowAttributes(Display(), Window(), &attrs))
   //         {
   //
   //            windowing_output_debug_string("::window::set_window_pos 1.3 xgetwindowattr failed");
   //
   //            return false;
   //
   //         }
   //
   //      }
   //
   //      bool bMove = !bNoMove;
   //
   //      bool bSize = !bNoSize;
   //
   //      if (bMove)
   //      {
   //
   //         if (bSize)
   //         {
   //
   //            windowing_output_debug_string("::window::set_window_pos Move Resize Window 1.4");
   //
   //#ifdef SET_WINDOW_POS_LOG
   //
   //            informationf("XMoveResizeWindow (%Display(), %d) - (%Display(), %d)", x, y, cx, cy);
   //
   //#endif
   //
   //            if (cx <= 0 || cy <= 0)
   //            {
   //
   //               cx = 1;
   //
   //               cy = 1;
   //
   //#ifdef SET_WINDOW_POS_LOG
   //
   //               informationf("Changing parameters... (%d, %d) - (%d, %d)", x, y, cx, cy);
   //
   //#endif
   //
   //            }
   //
   ////            if (x < 100 || y < 100)
   ////            {
   ////
   ////               informationf("XMoveResizeWindow x or y less than 100 ... (Win=%d) (%d, %d) - (%d, %d)", Window(), x, y, cx, cy);
   ////
   ////            }
   //
   //            //informationf("XMoveResizeWindow (Win=%d) (%d, %d) - (%d, %d) - (%d, %d)", Window(), x, y, cx, cy, x + cx, y + cy);
   //
   //            //information() << node()->get_callstack();
   //
   //            XMoveResizeWindow(Display(), Window(), x, y, cx, cy);
   //
   //
   ////            if(m_pwindow->puserinteraction->const_layout().design().display() == e_display_zoomed) {
   ////
   ////               x11_windowing()->_defer_position_and_size_message(m_pacmewindowingwindow);
   ////
   ////
   ////            }
   //
   //
   //         } else
   //         {
   //
   //            if (x < 100 || y < 100)
   //            {
   //
   //               informationf("XMoveWindow x or y less than 100 ... (Win=%d) (%d, %d) - (%d, %d)", Window(), x, y, cx, cy);
   //
   //            }
   //
   //            windowing_output_debug_string("::window::set_window_pos Move Window 1.4.1");
   //
   //            XMoveWindow(Display(), Window(), x, y);
   //
   //         }
   //
   //      } else if (bSize)
   //      {
   //
   //         windowing_output_debug_string("::window::set_window_pos Resize Window 1.4.2");
   //
   //         XResizeWindow(Display(), Window(), cx, cy);
   //
   //      }
   //
   //      //   if(bMove || bSize)
   //      //   {
   //      //
   //      //      if(attrs.override_redirect)
   //      //      {
   //      //
   //      //         if(!(m_pwindow->puserinteraction->m_ewindowflag & e_window_flag_arbitrary_positioning))
   //      //         {
   //      //
   //      //            XSetWindowAttributes set;
   //      //
   //      //            set.override_redirect = False;
   //      //
   //      //            if(!XChangeWindowAttributes(Display(), Window(), CWOverrideRedirect, &set))
   //      //            {
   //      //
   //      //               information() << "freebsd::interaction_impl::_native_create_window_ex failed to clear override_redirect";
   //      //
   //      //            }
   //      //
   //      //         }
   //      //
   //      //      }
   //      //
   //      //   }
   //
   //
   //      if (bHide)
   //      {
   //
   //         if (attrs.map_state == IsViewable)
   //         {
   //
   //            windowing_output_debug_string("::window::set_window_pos Withdraw Window 1.4.3");
   //
   //            XWithdrawWindow(Display(), Window(), Screen());
   //
   //         }
   //
   //      }
   //
   //      if (XGetWindowAttributes(Display(), Window(), &attrs) == 0)
   //      {
   //
   //         windowing_output_debug_string("::window::set_window_pos xgetwndattr 1.4.4");
   //
   //         return false;
   //
   //      }
   //
   //      if (attrs.map_state == IsViewable || bShow)
   //      {
   //
   //         if (!bNoZorder)
   //         {
   //
   //            if (zorder.m_ezorder == e_zorder_top_most)
   //            {
   //
   //               if (net_wm_state(::x11::e_atom_net_wm_state_above) != 1)
   //               {
   //
   //                  _wm_state_above_unlocked(true);
   //
   //               }
   //
   //               XRaiseWindow(Display(), Window());
   //
   //            } else if (zorder.m_ezorder == e_zorder_top)
   //            {
   //
   //               if (net_wm_state(::x11::e_atom_net_wm_state_above) != 0
   //                   || net_wm_state(::x11::e_atom_net_wm_state_below) != 0
   //                   || net_wm_state(::x11::e_atom_net_wm_state_hidden) != 0
   //                   || net_wm_state(::x11::e_atom_net_wm_state_maximized_horz) != 0
   //                   || net_wm_state(::x11::e_atom_net_wm_state_maximized_penn) != 0
   //                   || net_wm_state(::x11::e_atom_net_wm_state_fullscreen) != 0)
   //               {
   //
   //                  _wm_state_clear_unlocked(false);
   //
   //               }
   //
   //               XRaiseWindow(Display(), Window());
   //
   //            } else if (zorder.m_ezorder == e_zorder_bottom)
   //            {
   //
   //               if (net_wm_state(::x11::e_atom_net_wm_state_below) != 1)
   //               {
   //
   //                  _wm_state_below_unlocked(true);
   //
   //               }
   //
   //               XLowerWindow(Display(), Window());
   //
   //            }
   //
   //         }
   //
   //         //m_pwindow->puserinteraction->ModifyStyle(0, WS_VISIBLE, 0);
   //
   //      }
   ////      else
   ////      {
   ////
   ////         //m_pwindow->puserinteraction->ModifyStyle(WS_VISIBLE, 0, 0);
   ////
   ////      }
   //
   //      //m_pwindow->on_change_visibility();
   //
   //      windowing_output_debug_string("::window::set_window_pos 2");
   //
   //      return true;
   //
   //   }


   bool window::_configure_window_unlocked(const class ::zorder& zorder,
                                           const ::user::activation& useractivation, bool bNoZorder,
                                           ::e_display edisplay)
   {

      ::cast<::user::interaction> puserinteraction = m_pacmeuserinteraction;

      if (!(puserinteraction->m_ewindowflag & e_window_flag_window_created))
      {

         return false;

      }

      return true;

   }


   bool window::_strict_set_window_position_unlocked(int x, int y, int cx, int cy, bool bNoMove, bool bNoSize)
   {

      return ::windowing::window::_strict_set_window_position_unlocked(x, y, cx, cy, bNoMove, bNoSize);

      //      if (!bNoMove)
      //      {
      //
      //         gtk_window_move(GTK_WINDOW(m_pgtkwidget), x, y);
      //
      //         m_pointWindow.x = x;
      //
      //         m_pointWindow.y = y;
      //
      //      }
      //
      //      if (!bNoSize)
      //      {
      //
      //         gtk_window_resize(GTK_WINDOW(m_pgtkwidget), cx, cy);
      //
      //         m_sizeWindow.cx = cx;
      //
      //         m_sizeWindow.cy = cy;
      //
      //      }

      return true;

   }


   //   ::i32_bool window::show_window(
   //                        const ::e_display &edisplay,
   //                        const ::user::e_activation &useractivation
   //   )
   //   {
   //
   //      x11_sync([oswindow, edisplay, useractivation]()
   //               {
   //
   //                  return oswindow->
   //                     show_window(edisplay, useractivation
   //                  );
   //
   //               });
   //
   //      return true;
   //
   //   }


   //   iptr get_window_long_ptr(window *pdata, int
   //   nIndex)
   //   {
   //
   //      return pdata->
   //         get_window_long_ptr(nIndex);
   //
   //   }


   //   iptr set_window_long_ptr(window *pdata, int
   //   nIndex,
   //                            iptr i
   //   )
   //   {
   //
   //      return pdata->
   //         set_window_long_ptr(nIndex, i
   //      );
   //
   //   }


   void window::set_window_text(const ::scoped_string& scopedstr)
   {

      ::string title(scopedstr);
      main_send([this, title]()
      {
         if (m_pgtkwidget)
            gtk_window_set_title(GTK_WINDOW(m_pgtkwidget), title.c_str());
      });

      //      m_strWindowText = pszString;

      //windowing_output_debug_string("\nfreebsd::interaction_impl::set_window_text");

      //fflush(stdout);

      //x11_store_name(m_pacmewindowingwindow, m_strWindowText);

      //x11_store_name(scopedstr);

      //windowing_output_debug_string("\nfreebsd::interaction_impl::set_window_text END");

      //fflush(stdout);

   }


   void window::set_tool_window(bool bSet)
   {

      //wm_toolwindow(bSet);

      //return ::success;

   }


   void window::set_mouse_cursor2(::windowing::cursor* pcursor)
   {

      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      //      display_lock displaylock(x11_display()->__x11_display());
      //
      //      Atom net_wm_icon = x11_display()->intern_atom("_BAMF_DESKTOP_FILE", False);
      //
      //      Atom cardinal = x11_display()->intern_atom("STRING", False);
      //
      //      int ixa = XA_STRING;
      //
      //      ::file::path path = pcursor->get_file_path();
      //
      //      int status = XChangeProperty(
      //         Display(),
      //         Window(),
      //         net_wm_icon,
      //         ixa,
      //         8,
      //         PropModeReplace,
      //         (const unsigned char *) (const_char_pointer )path,
      //         path.length());
      //
      //      informationf("----> freebsd::interaction_impl::bamf_set_icon END");
      //
      //      fflush(stdout);
      //
      //      if (status != 0)
      //      {
      //
      //         throw ::exception(error_failed);
      //
      //      }


      //return true;

   }


   void window::set_mouse_cursor(::windowing::cursor* pcursor)
   {

      ::windowing::window::set_mouse_cursor(pcursor);

      ::cast<::windowing_gtk3::cursor> pgtk3cursor = pcursor;

      if (pgtk3cursor)
      {

         //      GdkWindow *gdk_window = gtk_widget_get_window(widget);
         //      GdkDisplay *display = gdk_window_get_display(gdk_window);
         //
         //      GdkCursor *cursor = NULL;
         //      if (edge & RESIZE_LEFT || edge & RESIZE_RIGHT)
         //         cursor = gdk_cursor_new_for_display(display, GDK_SB_H_DOUBLE_ARROW);
         //      else if (edge & RESIZE_TOP || edge & RESIZE_BOTTOM)
         //         cursor = gdk_cursor_new_for_display(display, GDK_SB_V_DOUBLE_ARROW);


         auto pgdkwindow = gtk_widget_get_window(m_pgtkwidget);

         pgtk3cursor->_create_os_cursor();

         gdk_window_set_cursor(pgdkwindow, pgtk3cursor->m_pgdkcursor);


      }

      //windowing()->set_mouse_cursor2(pcursor);

   }


   //   string window::x11_get_name()
   //   {
   //
   //      return ::x11_get_name(Display(), Window());
   //
   //   }
   //
   //
   //   bool window::x11_get_window_rect(::i32_rectangle * prectangle)
   //   {
   //
   //      return ::x11_get_window_rect(Display(), Window(), prectangle);
   //
   //   }


   ::e_status window::window_rectangle(::i32_rectangle* prectangle)
   {

      //return x11_get_window_rect(prectangle) ? ::success : ::error_failed;

      return ::success;

   }


   //   bool window::x11_get_client_rect(::i32_rectangle * prectangle)
   //   {
   //
   //      //return ::x11_get_client_rect(Display(), Window(), prectangle);
   //
   //      return ::success;
   //
   //   }


   ::e_status window::rectangle(::i32_rectangle* prectangle)
   {

      //return x11_get_client_rect(prectangle) ? ::success : error_failed;
      return ::success;


   }


   //   void window::upper_window_rects(i32_rectangle_array & ra)
   //   {
   //
   //      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
   //
   ////      ra.erase_all();
   ////
   ////      windowing_output_debug_string("::GetFocus 1");
   ////
   ////#ifdef display_lock_LOCK_LOG
   ////
   ////      b_prevent_display_lock_lock_log = false;
   ////
   ////#endif
   ////
   ////      display_lock displaylock(x11_display()->__x11_display());
   ////
   ////      windowing_output_debug_string("::GetFocus 1.01");
   ////
   ////      auto windowa = x11_display()->x11_window_list();
   ////
   ////      if (windowa.last() == Window())
   ////      {
   ////
   ////         return;
   ////
   ////      }
   ////
   ////      auto iFind = windowa.find_last(Window());
   ////
   ////      if (not_found(iFind))
   ////      {
   ////
   ////         return;
   ////
   ////      }
   ////
   ////      ::i32_rectangle rectangle;
   ////
   ////      x11_get_window_rect(&rectangle);
   ////
   //////r = oswindow->m_pwindow->puserinteraction->window_rectangle();
   ////
   //////string strTopic = x11_get_name(x11_display(), Window());
   ////
   ////      ::i32_rectangle rectangleTest;
   ////
   ////      for (iFind++; iFind < windowa.get_size(); iFind++)
   ////      {
   ////
   //////string strItem = x11_get_name(x11_display(), windowa[iFind]);
   ////
   ////         ::i32_rectangle rectangleHigher;
   ////
   ////         if (::x11_get_window_rect(Display(), windowa[iFind], &rectangleHigher))
   ////         {
   ////
   ////            ra.add(rectangleHigher);
   ////
   ////         }
   ////
   ////      }
   //
   //   }


   void window::set_active_window()
   {

      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      information() << "::windowing_gtk3::window::set_active_window";

      main_post([this]()
      {

         windowing_output_debug_string("::set_active_window 1");

         //         display_lock displaylock(x11_display()->__x11_display());

         _set_active_window_unlocked();

         //         XEvent xev;
         //
         //         zero(xev);
         //
         //         auto windowRoot = DefaultRootWindow(Display());
         //
         //         Atom atomActiveWindow = x11_display()->intern_atom("_NET_ACTIVE_WINDOW", False);
         //
         //         xev.xclient.type = ClientMessage;
         //         xev.xclient.send_event = True;
         //         xev.xclient.display = Display();
         //         xev.xclient.window = Window();
         //         xev.xclient.message_type = atomActiveWindow;
         //         xev.xclient.format = 32;
         //         xev.xclient.data.l[0] = 1;
         //         xev.xclient.data.l[1] = 0;
         //         xev.xclient.data.l[2] = 0;
         //         xev.xclient.data.l[3] = 0;
         //         xev.xclient.data.l[4] = 0;
         //
         //         XSendEvent(Display(), windowRoot, False, SubstructureRedirectMask | SubstructureNotifyMask, &xev);
         //
         //         windowing_output_debug_string("::set_active_window 2");

      });

      //      //auto estatus =
      //      //
      //      set_keyboard_focus();
      //
      ////      if (!estatus)
      ////      {
      ////
      ////         return estatus;
      ////
      ////      }
      ////
      ////      return estatus;

   }


   void window::_set_active_window_unlocked()
   {

      ::cast<::user::interaction> puserinteraction = m_pacmeuserinteraction;

      if (!(puserinteraction->m_ewindowflag & e_window_flag_window_created))
      {

         // if (puserinteraction->const_layout().design().activation().m_eactivation == ::user::e_activation_default)
         // {
         //
         //    puserinteraction->layout().m_statea[::user::e_layout_sketch].activation().m_eactivation =
         //       ::user::e_activation_set_active;
         //
         // }

         return;

      }


      //synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      {

         windowing_output_debug_string("::set_active_window 1");

         //display_lock displaylock(x11_display()->__x11_display());

         //         XEvent xev;
         //
         //         zero(xev);

         //         auto windowRoot = DefaultRootWindow(Display());
         //
         //         Atom atomActiveWindow = x11_display()->_intern_atom_unlocked("_NET_ACTIVE_WINDOW", False);
         //
         //         xev.xclient.type = ClientMessage;
         //         xev.xclient.send_event = True;
         //         xev.xclient.display = Display();
         //         xev.xclient.window = Window();
         //         xev.xclient.message_type = atomActiveWindow;
         //         xev.xclient.format = 32;
         //         xev.xclient.data.l[0] = 1;
         //         xev.xclient.data.l[1] = 0;
         //         xev.xclient.data.l[2] = 0;
         //         xev.xclient.data.l[3] = 0;
         //         xev.xclient.data.l[4] = 0;
         //
         //         XSendEvent(Display(), windowRoot, False, SubstructureRedirectMask | SubstructureNotifyMask, &xev);
         //
         //         windowing_output_debug_string("::set_active_window 2");

      }

      //auto estatus =
      //
      set_keyboard_focus();

      //struct SDL_WaylandInput * input = data->input;
      //SDL_Window *focus = SDL_GetKeyboardFocus();
      //struct wl_surface *requesting_surface = focus ? focus->driverdata->surface : NULL;

      //__activate_window(true);

      //      if (!estatus)
      //      {
      //
      //         return estatus;
      //
      //      }
      //
      //      return estatus;

   }


   /// should be run at user_thread
   void window::set_foreground_window(::user::activation_token* puseractivationtoken)
   {

      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      //display_lock displaylock(x11_display()->__x11_display());

      _set_foreground_window_unlocked(puseractivationtoken);

      //      XRaiseWindow(Display(), Window());
      //
      //      XSetInputFocus(Display(), Window(), RevertToNone, CurrentTime);

      //return true;

   }


   /// should be run at user_thread
   void window::_set_foreground_window_unlocked(::user::activation_token* puseractivationtoken)
   {

      ////      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
      ////
      ////      display_lock displaylock(x11_display()->__x11_display());
      //
      //      XRaiseWindow(Display(), Window());
      //
      //      XSetInputFocus(Display(), Window(), RevertToNone, CurrentTime);
      //
      //      //return true;

      ::cast<::common_gtk::activation_token> pactivationtoken = puseractivationtoken;

      if (pactivationtoken)
      {

         gtk_window_present_with_time(GTK_WINDOW(m_pgtkwidget), pactivationtoken->m_time);

      }
      else
      {

         gtk_window_present(GTK_WINDOW(m_pgtkwidget));

      }

   }


   void window::bring_to_front()
   {

      auto pgdkwindow = gtk_widget_get_window(m_pgtkwidget);

      gdk_window_raise(pgdkwindow);

   }


   //   Window window::_get_window_relative(enum_relative erelative, ::Window * windowa, int numItems)
   //   {
   //
   //      if (::is_null(windowa))
   //      {
   //
   //         windowing_output_debug_string("::_get_window_relative");
   //
   //         return 0;
   //
   //      }
   //
   //      ::Window window = 0;
   //
   //      switch (erelative)
   //      {
   //
   //         case e_relative_first_sibling:
   //         {
   //
   //            window = windowa[0];
   //
   //         }
   //            break;
   //
   //         case e_relative_last_sibling:
   //         {
   //
   //            window = windowa[numItems - 1];
   //
   //         }
   //            break;
   //
   //         case e_relative_next_sibling:
   //         case e_relative_previous_sibling:
   //         {
   //
   //            int iFound = -1;
   //
   //            for (int i = 0; i < numItems; i++)
   //            {
   //
   //               if (windowa[i] == Window())
   //               {
   //
   //                  iFound = i;
   //
   //                  break;
   //
   //               }
   //
   //            }
   //
   //            if (iFound < 0)
   //            {
   //
   //               return 0;
   //
   //            }
   //
   //            if (erelative == e_relative_next_sibling)
   //            {
   //
   //               if (iFound + 1 >= numItems)
   //               {
   //
   //                  return 0;
   //
   //               }
   //
   //               window = windowa[iFound + 1];
   //
   //            } else if (erelative == e_relative_previous_sibling)
   //            {
   //
   //               if (iFound - 1 < 0)
   //               {
   //
   //                  return 0;
   //
   //               }
   //
   //               window = windowa[iFound - 1];
   //
   //            } else
   //            {
   //
   //               return 0;
   //
   //            }
   //
   //         }
   //         default:
   //         {
   //
   //            return 0;
   //
   //         }
   //
   //      }
   //
   //      return window;
   //
   //   }


   //   ::windowing::window * window::get_window(enum_relative erelative)
   //   {
   //
   //      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
   //
   //      ::Window window = 0;
   //
   //      windowing_output_debug_string("::get_window 1");
   //
   //      display_lock displaylock(x11_display()->__x11_display());
   //
   //      if (erelative == e_relative_first_sibling ||
   //          erelative == e_relative_last_sibling ||
   //          erelative == e_relative_next_sibling ||
   //          erelative == e_relative_previous_sibling)
   //      {
   //
   //         ::oswindow oswindowParent = get_parent();
   //
   //         if (oswindowParent == nullptr)
   //         {
   //
   //            Atom atomNetClientListStacking = x11_display()->intern_atom("_NET_CLIENT_LIST_STACKING", False);
   //
   //            Atom atomActualType;
   //
   //            int format;
   //
   //            unsigned long numItems, bytesAfter;
   //
   //            ::Window * windowa = nullptr;
   //
   //            int status = XGetWindowProperty(
   //               Display(),
   //               RootWindow(Display(), Screen()),
   //               atomNetClientListStacking,
   //               0L,
   //               1024,
   //               false,
   //               AnyPropertyType,
   //               &atomActualType,
   //               &format,
   //               &numItems,
   //               &bytesAfter,
   //               (unsigned char **) &windowa);
   //
   //            if (status >= Success && numItems)
   //            {
   //
   //               window = _get_window_relative(erelative, windowa, numItems);
   //
   //            }
   //
   //            if (windowa != NULL)
   //            {
   //
   //               XFree(windowa);
   //
   //            }
   //
   //         } else
   //         {
   //
   //            ::Window root = 0;
   //            ::Window parent = 0;
   //            ::Window * pchildren = nullptr;
   //            ::u32 numItems = 0;
   //
   //            int status = XQueryTree(Display(), Window(),
   //                                    &root, &parent, &pchildren, &numItems);
   //
   //            if (status >= Success && numItems)
   //            {
   //
   //               window = _get_window_relative(erelative, pchildren, numItems);
   //
   //            }
   //
   //            if (pchildren != nullptr)
   //            {
   //
   //               XFree(pchildren);
   //
   //            }
   //
   //         }
   //
   //      } else
   //      {
   //
   //         ::Window root = 0;
   //         ::Window parent = 0;
   //         ::Window * pchildren = nullptr;
   //         ::u32 numItems = 0;
   //
   //         int status = XQueryTree(Display(), Window(),
   //                                 &root, &parent, &pchildren, &numItems);
   //
   //         if (status >= Success && numItems)
   //         {
   //
   //            if (erelative == e_relative_first_child)
   //            {
   //
   //               window = pchildren[0];
   //
   //            } else if (erelative == e_relative_last_child)
   //            {
   //
   //               window = pchildren[numItems - 1];
   //
   //            }
   //
   //         }
   //
   //         if (pchildren != nullptr)
   //         {
   //
   //            XFree(pchildren);
   //
   //         }
   //
   //      }
   //
   //      auto pwindowx11 = x11_display()->_window(window);
   //
   //      if (::is_null(pwindowx11))
   //      {
   //
   //         return nullptr;
   //
   //      }
   //
   //      return pwindowx11;
   //
   //   }


   void window::destroy_window()
   {

      if (has_destroying_flag())
      {

         return;

      }

      ::pointer<::user::interaction> pinteraction = m_pacmeuserinteraction;

      //set_flag(e_flag_destroying);

      ::string strType = ::type(pinteraction).name();

      set_destroying_flag();

      bool bOk = false;

      //auto pinteraction = puserinteraction;

      //auto pwindow = this;

      ///if (::is_set(pwindow))
      main_send([this, strType, pinteraction]()
      {

         pinteraction->message_handler(::user::e_message_destroy, 0, 0);

         _destroy_window();

         pinteraction->message_handler(::user::e_message_non_client_destroy, 0, 0);

         destroy();

      });


      // bool bOk = false;
      //
      // auto pwindow = this;
      //
      // if (::is_set(pwindow))
      // {
      //
      //    ::pointer<::user::interaction> pinteraction = pwindow->puserinteraction;
      //
      //    if (pinteraction.is_set())
      //    {
      //
      //       pinteraction->send_message(e_message_destroy, 0, 0);
      //
      //    }
      //
      // }
      //
      // // if (::is_set(m_pxdgtoplevel))
      // // {
      // //
      // //    xdg_toplevel_destroy(m_pxdgtoplevel);
      // //
      // //    m_pxdgtoplevel = nullptr;
      // //
      // // }
      // //
      // // if (::is_set(m_pwlsurface))
      // // {
      // //
      // //    wl_surface_destroy(m_pwlsurface);
      // //
      // // }
      //
      // ::windowing::window::destroy_window();
      //
      // if (::is_set(pwindow))
      // {
      //
      //    ::pointer<::user::interaction> pinteraction = pwindow->puserinteraction;
      //
      //    if (pinteraction.is_set())
      //    {
      //
      //       pinteraction->send_message(e_message_non_client_destroy, 0, 0);
      //
      //    }
      //
      // }

   }


   bool window::is_window()
   {

      //      if (::oswindow_data::s_pdataptra->find_first(oswindow) < 0)
      //      {
      //
      //         return false;
      //
      //      }

      //return true;

      return true;

   }


   //   comparable_array<Atom> window::_wm_get_list_unlocked(Atom atomList)
   //   {
   //
   //      comparable_array<Atom> atoma;
   //
   //      if (atomList == None)
   //      {
   //
   //         return atoma;
   //
   //      }
   //
   //      Atom actual_type;
   //
   //      int actual_format;
   //
   //      unsigned long int bytes_after;
   //
   //      Atom * patoms = nullptr;
   //
   //      long ::u32 num_items = 0;
   //
   //      XGetWindowProperty(Display(), Window(), atomList, 0, 1024,
   //                         False, XA_ATOM, &actual_type, &actual_format,
   //                         &num_items,
   //                         &bytes_after, (unsigned char **) &patoms);
   //
   //      atoma.set_size(num_items);
   //
   //      memcpy(atoma.data(), patoms, atoma.get_size_in_bytes());
   //
   //      XFree(patoms);
   //
   //      return atoma;
   //
   //   }
   //
   //
   //   {
   //
   //      auto pdisplay = x11_display();
   //
   //      return _wm_get_list_unlocked(pdisplay->m_atomNetWmState);
   //
   ////      bNetWmStateHidden = atoma.contains(pdisplay->m_atomNetWmStateHidden);
   ////
   ////      bNetWmStateMaximized = atoma.contains(pdisplay->m_atomNetWmStateMaximizedHorz)
   ////         || atoma.contains(pdisplay->m_atomNetWmStateMaximizedVert);
   ////
   ////      bNetWmStateFocused = atoma.contains(pdisplay->m_atomNetWmStateFocused);
   //
   //   }
   //
   //
   //   int window::_wm_test_list_unlocked(Atom atomList, Atom atomFlag)
   //   {
   //
   ////      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
   //
   //      Atom actual_type;
   //
   //      int actual_format;
   //
   //      unsigned long i;
   //
   //      auto atoma = _wm_get_list_unlocked(atomList);
   //
   //      if (atoma.is_empty())
   //      {
   //
   //         return 0;
   //
   //      }
   //
   //      bool bFind = atoma.contains(atomFlag);
   //
   //      return bFind ? 1 : 0;
   //
   //   }
   //
   //
   //   int window::_wm_test_state_unlocked(const_char_pointer pszNetStateFlag)
   //   {
   //
   //      //synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
   //
   //      Atom atomFlag = x11_display()->_intern_atom_unlocked(scopedstrNetStateFlag, 1);
   //
   //      if (atomFlag == None)
   //      {
   //
   //         windowing_output_debug_string("ERROR: cannot find atom for " + string(scopedstrNetStateFlag) + "!\n");
   //
   //         return 0;
   //
   //      }
   //
   //      Atom atomNetState = x11_display()->_intern_atom_unlocked("_NET_WM_STATE", 1);
   //
   //      if (atomNetState == None)
   //      {
   //
   //         windowing_output_debug_string("ERROR: cannot find atom for _NET_WM_STATE !\n");
   //
   //         return 0;
   //
   //      }
   //
   //      return _wm_test_list_unlocked(atomNetState, atomFlag);
   //
   //   }
   //
   //
   //   int window::wm_test_state(const_char_pointer pszNetStateFlag)
   //   {
   //
   //      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
   //
   //      windowing_output_debug_string("::wm_test_state 1");
   //
   //      display_lock displaylock(x11_display()->__x11_display());
   //
   //      if (x11_display()->is_null())
   //      {
   //
   //         windowing_output_debug_string("::wm_test_state 1.1");
   //
   //         return 0;
   //
   //      }
   //
   //      int i = _wm_test_state_unlocked(scopedstrNetStateFlag);
   //
   //      windowing_output_debug_string("::wm_test_state 2");
   //
   //      return i;
   //
   //   }
   //
   //
   //   bool window::_wm_add_remove_list_unlocked(Atom atomList, Atom atomFlag, bool bSet)
   //   {
   //
   //      if (atomFlag == None)
   //      {
   //
   //         return false;
   //
   //      }
   //
   //      if (atomList == None)
   //      {
   //
   //         return false;
   //
   //      }
   //
   //      if (bSet)
   //      {
   //
   //         if (!_wm_test_list_unlocked(atomList, atomFlag))
   //         {
   //
   //            XChangeProperty(Display(), Window(), atomList, XA_ATOM, 32, PropModeAppend, (unsigned char *) &atomFlag, 1);
   //
   //         }
   //
   //      }
   //      else
   //      {
   //
   //         unsigned long num_items;
   //
   //         auto atoma = _wm_get_list_unlocked(atomList);
   //
   //         if (atoma.is_empty())
   //         {
   //
   //            return false;
   //
   //         }
   //
   //         auto iFind = -1;
   //
   //         int i;
   //
   //         for (i = 0; i < num_items; i++)
   //         {
   //
   //            if (atoma[i] == atomFlag)
   //            {
   //
   //               iFind = i;
   //
   //               break;
   //
   //            }
   //
   //         }
   //
   //         if (::not_found(iFind))
   //         {
   //
   //            atoma.erase_at(iFind);
   //
   //            XChangeProperty(Display(), Window(), atomList, XA_ATOM, 32, PropModeReplace, (unsigned char *) atoma.data(),
   //                            atoma.size());
   //
   //         }
   //
   //      }
   //
   //      return true;
   //
   //   }
   //
   //
   bool window::has_mouse_capture()
   {

      ::cast<::windowing_gtk3::windowing> pgtk3windowing = system()->windowing();

      if (!pgtk3windowing)
      {

         return false;

      }

      auto pgtk3windowMouseCapture = pgtk3windowing->get_mouse_capture(nullptr);

      if (!pgtk3windowMouseCapture)
      {

         return false;

      }

      if (pgtk3windowMouseCapture == this)
      {

         return true;

      }

      return false;

   }


   bool window::has_keyboard_focus()
   {

      //      auto pdisplay = x11_display();
      //
      //      if (::is_null(pdisplay))
      //      {
      //
      //         return false;
      //
      //      }
      //
      //      auto pwindowFocus = pdisplay->m_pwindowKeyboardFocus;
      //
      //      if (::is_null(pwindowFocus))
      //      {
      //
      //         return false;
      //
      //      }
      //
      //      auto pimplFocus = pwindowFocus->m_pwindow;
      //
      //      if (::is_null(pimplFocus))
      //      {
      //
      //         return false;
      //
      //      }
      //
      //      auto pinteractionFocus = pimplFocus->puserinteraction;
      //
      //      if (::is_null(pinteractionFocus))
      //      {
      //
      //         return false;
      //
      //      }
      //
      //      if (!(pinteractionFocus->m_ewindowflag & ::e_window_flag_focus))
      //      {
      //
      //         return false;
      //
      //      }
      //
      //return m_bHasKeyboardFocus;
      return m_bHasFocusCached;

   }


   //
   //
   //   /// should be run in user thread
   //   ::e_status window::x11_store_name(const_char_pointer pszName)
   //   {
   //
   //      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
   //
   //      display_lock displaylock(x11_display()->__x11_display());
   //
   //      XStoreName(Display(), Window(), pszName);
   //
   //      return ::success;
   //
   //   }
   //

   //   string window::x11_get_name()
   //   {
   //
   //      string str;
   //
   //      char *name = NULL;
   //      int status = XFetchName(Display(), Window(), &name);
   //      if (status >= Success)
   //      {
   //         str = name;
   //      }
   //      XFree(name);
   //      return str;
   //
   //   }

   //// should be called in user_thread
   //   ::i32_bool window::x11_get_window_rect(::i32_rectangle *prectangle)
   //   {
   //
   //      XWindowAttributes attrs;
   //
   //      if (!XGetWindowAttributes(Display(), window, &attrs))
   //      {
   //
   //         windowing_output_debug_string("::x11_get_window_rect 1.1 (xgetwindowattributes failed)");
   //
   //         return false;
   //
   //      }
   //
   //      int x = 0;
   //
   //      int y = 0;
   //
   //      int screen = XDefaultScreen((Display *) d);
   //
   //      Window windowRoot = RootWindow((Display *) Display(), screen);
   //
   //      Window child;
   //
   //      XTranslateCoordinates(Display(), window, windowRoot, 0, 0, &x, &y, &child);
   //
   //      prectangle->left = x + attrs.x;
   //
   //      prectangle->top = y + attrs.y;
   //
   //      prectangle->right = x + attrs.x + attrs.width;
   //
   //      prectangle->bottom = y + attrs.y + attrs.height;
   //
   //
   //      windowing_output_debug_string("::x11_get_window_rect 2");
   //
   //      return true;
   //
   //   }

   //   ::i32_bool window::this->rectangle(::i32_rectangle *prectangle)
   //   {
   //
   //      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
   //
   //      display_lock displaylock(x11_display()->__x11_display());
   //
   //      if (x11_display()->is_null())
   //      {
   //
   //         windowing_output_debug_string("::this->rectangle 1.1 (display is null)");
   //
   //         return false;
   //
   //      }
   //
   //      XWindowAttributes attr;
   //
   //      if (XGetWindowAttributes(Display(), Window(), &attr) == 0)
   //      {
   //
   //         windowing_output_debug_string("::this->rectangle 1.2 (xgetwindowattributes failed");
   //
   //         return false;
   //
   //      }
   //
   //      prectangle->left = 0;
   //
   //      prectangle->top = 0;
   //
   //      prectangle->right = prectangle->left + attr.width;
   //
   //      prectangle->bottom = prectangle->top + attr.height;
   //
   //      windowing_output_debug_string("::this->rectangle 2");
   //
   //      return true;
   //
   //   }


   void window::__update_graphics_buffer()
   {

      main_post([this]()
      {


         auto pbuffer = m_pgraphicsgraphics;
         
         //::cast < ::user::interaction > puserinteraction = m_pacmeuserinteraction;

         //if (::is_set(pimpl))
         {

            pbuffer->update_screen();

         }

      });

      //}
      //);

   }


   void window::window_update_screen()
   {

      if (has_destroying_flag() || !m_pgraphicsthread || m_pgraphicsthread->has_finishing_flag())
      {

         return;

      }

      main_post([this]()
      {
         if (has_destroying_flag() || !m_pgraphicsthread || m_pgraphicsthread->has_finishing_flag())
         {

            return;

         }

         set_window_position_unlocked();

         //configure_window_unlocked();

         // Queue the drawing area for a redraw
         //gtk_widget_queue_draw(m_pdrawingarea);
         gtk_widget_queue_draw(m_pgtkwidget);

      });

#if MORE_LOG
      information() << "window_do_update_screen";
#endif

      //      if(m_interlockedPostedScreenUpdate > 0)
      //      {
      //
      //         return;
      //
      //      }
      //
      //      m_interlockedPostedScreenUpdate++;

      //windowing()->windowing_post([this]()
      //                          {

      {

         //         synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

         //display_lock displayLock(x11_display()->__x11_display());

         //       auto pimpl = m_pwindow;

         //         if(m_bDoneFirstMapping)
         //         {
         //
         //            configure_window_unlocked();
         //
         //         }

         //pimpl->m_pgraphicsgraphics->update_screen();

         //pbuffer->update_screen();

      }

      //      auto pimpl = m_pwindow;
      //
      //      pimpl->m_pgraphicsthread->on_graphics_thread_iteration_end();

      //                                  });

      //m_interlockedPostedScreenUpdate--;

   }


   //   void window::_window_request_presentation_locked()
   //   {
   //
   //      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
   //
   //      display_lock displayLock(x11_display()->__x11_display());
   //
   //      auto pimpl = m_pwindow;
   //
   //      if (::is_set(pimpl))
   //      {
   //
   //         pimpl->_window_request_presentation_unlocked();
   //
   //      }
   //
   //   }


   //   void window::_on_visual_changed_unlocked()
   //   {
   //
   //   }


   ::windowing::window* window::get_mouse_capture()
   {

      auto pgtkwindowgroup = gtk_window_get_group(nullptr);

      auto pgtkwidget = gtk_window_group_get_current_grab(pgtkwindowgroup);

      return dynamic_cast<::windowing::window *>(gtk3_display()->m_windowmap[pgtkwidget].m_p);

   }


   //   void window::set_mouse_capture()
   //   {
   //
   //      auto pthread = m_pwindow->puserinteraction->m_pthreadUserInteraction;
   //
   //      windowing()->set_mouse_capture(pthread, this);
   //
   //      //::pointer < ::windowing_gtk3::display > pwaylanddisplay = m_pdisplay;
   //
   //      //pwaylanddisplay->__capture_mouse(this, pwaylanddisplay->m_uLastButtonSerial);
   //
   //
   ////      m_pwindowing->windowing_post([this]()
   ////                                   {
   ////
   ////                                      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
   ////
   //////                                      display_lock displaylock(x11_display()->__x11_display());
   ////
   ////                                      information() << "XGrabPointer";
   //////
   //////                                      auto grabStatus = XGrabPointer(Display(), Window(), False,
   //////                                                                     ButtonPressMask | ButtonReleaseMask |
   //////                                                                     PointerMotionMask,
   //////                                                                     GrabModeAsync, GrabModeAsync, None, None,
   //////                                                                     CurrentTime);
   ////
   //////                                      if (grabStatus != GrabSuccess)
   //////                                      {
   //////
   //////                                         windowing_output_debug_string("\noswindow_data::SetCapture 2.1");
   //////
   //////                                         return;
   //////
   //////                                      }
   ////
   //////                                      auto pdisplay = x11_display();
   //////
   //////                                      if (pdisplay)
   //////                                      {
   //////
   //////                                         pdisplay->_on_capture_changed_to(this);
   //////
   //////                                      }
   ////
   ////                                      windowing_output_debug_string("\noswindow_data::SetCapture 2");
   ////
   ////                                   });
   ////
   ////      //return ::success;
   //
   //   }
   //
   //
   //   void window::release_mouse_capture()
   //   {
   //
   //      auto pthread = m_pwindow->puserinteraction->m_pthreadUserInteraction;
   //
   //      windowing()->release_mouse_capture(pthread);
   //
   //   }


   void window::set_keyboard_focus()
   {

      synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      // if (m_pwlsurface == nullptr)
      // {
      //
      //    return;
      //
      //    //throw ::exception(error_failed);
      //
      // }
      //
      // windowing_output_debug_string("\nwindow(x11)::set_keyboard_focus 1");
      //
      // //display_lock displaylock(x11_display()->__x11_display());

      _set_keyboard_focus_unlocked();

      //      if (!is_window())
      //      {
      //
      //         windowing_output_debug_string("\nwindow(x11)::set_keyboard_focus 1.1");
      //
      //         throw ::exception(error_failed);
      //
      //      }
      //
      //      if (!XSetInputFocus(Display(), Window(), RevertToNone, CurrentTime))
      //      {
      //
      //         windowing_output_debug_string("\nwindow(x11)::set_keyboard_focus 1.3");
      //
      //         throw ::exception(error_failed);
      //
      //      }
      //
      //      windowing_output_debug_string("\nwindow(x11)::set_keyboard_focus 2");

      //return ::success;

   }


   void window::_set_keyboard_focus_unlocked()
   {

      //synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      //       if (m_pwlsurface == 0)
      //       {
      //
      //          throw ::exception(error_failed);
      //
      //       }
      //
      //       windowing_output_debug_string("\nwindow(x11)::set_keyboard_focus 1");
      //
      //       //display_lock displaylock(x11_display()->__x11_display());
      //
      //       if (!is_window())
      //       {
      //
      //          windowing_output_debug_string("\nwindow(x11)::set_keyboard_focus 1.1");
      //
      //          throw ::exception(error_failed);
      //
      //       }
      //
      // //      if (!XSetInputFocus(Display(), Window(), RevertToNone, CurrentTime))
      // //      {
      // //
      // //         windowing_output_debug_string("\nwindow(x11)::set_keyboard_focus 1.3");
      // //
      // //         throw ::exception(error_failed);
      // //
      // //      }
      //
      //       windowing_output_debug_string("\nwindow(x11)::set_keyboard_focus 2");
      //
      //       //return ::success;

   }


   void window::_on_preedit_changed()
   {
      //auto pimcontext = gtk_widget_get_im_context(m_pdrawingarea);

      // Get the pre-edit string and its attributes
      // gchar *preedit_text = NULL;
      // //PangoAttrList *attrs = NULL;
      // //gint cursor_pos = -1;
      //
      // gtk_im_context_get_preedit_string(m_pimcontext, &preedit_text, NULL, NULL);
      //
      // ::string strText(preedit_text);
      //
      // if(strText.has_character())
      // {
      //
      //    _on_text(strText);
      //
      // }
      // g_free(preedit_text);


   }


   bool window::is_active_window()
   {

      return ::windowing::window::is_active_window();

   }


   //    void window::bring_to_front()
   //    {
   //
   // //       synchronous_lock synchronouslock(user_synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);
   // //
   // //       if (m_pwlsurface == 0)
   // //       {
   // //
   // //          throw ::exception(error_failed);
   // //
   // //       }
   // //
   // //       windowing_output_debug_string("\nwindow(x11)::set_keyboard_focus 1");
   // //
   // // //      display_lock displaylock(x11_display()->__x11_display());
   // // //
   // // //      XRaiseWindow(displaylock.m_pdisplay, Window());
   // //
   // //       //return ::success;
   //
   //    }


   //   bool window::presentation_complete()
   //   {
   //
   //      return m_pwindow->m_pgraphics->presentation_complete();
   //
   //   }


   void window::_on_end_paint()
   {

      //      if(m_enetwmsync == window::e_net_wm_sync_wait_paint)
      //      {
      //
      //         m_enetwmsync == window::e_net_wm_sync_none;
      //
      //         if (!XSyncValueIsZero(m_xsyncvalueNetWmSync))
      //         {
      //
      //            x_change_property(
      //               x11_display()->m_atomNetWmSyncRequestCounter,
      //               XA_CARDINAL,
      //               32,
      //               PropModeReplace,
      //               (const unsigned char *) &m_xsyncvalueNetWmSync, 1);
      //
      //            XSyncIntToValue(&m_xsyncvalueNetWmSync, 0);
      //
      //         }
      //
      //      }
      //


   }


   //   void window::_enable_net_wm_sync()
   //   {
   //
   //      if (m_xsynccounterNetWmSync != None)
   //      {
   //
   //         return;
   //
   //      }
   //
   //      //return;
   //
   //      auto atomWmProtocols = x11_display()->m_atomWmProtocols;
   //
   //      auto atomNetWmSyncRequest = x11_display()->m_atomNetWmSyncRequest;
   //
   //      m_enetwmsync = e_net_wm_sync_none;
   //
   //      _wm_add_remove_list_unlocked(atomWmProtocols, atomNetWmSyncRequest, true);
   //
   //      {
   //
   //         XSyncValue xsyncvalue;
   //
   //         XSyncIntToValue(&xsyncvalue, 1);
   //
   //         m_xsynccounterNetWmSync = XSyncCreateCounter(x11_display()->__x11_display(), xsyncvalue);
   //
   //      }
   //
   //      auto atomNetWmSyncRequestCounter = x11_display()->m_atomNetWmSyncRequestCounter;
   //
   //      x_change_property(atomNetWmSyncRequestCounter,
   //                        XA_CARDINAL, 32, PropModeReplace, (const unsigned char *) &m_xsynccounterNetWmSync,
   //                        1);
   //
   //      XSyncIntToValue(&m_xsyncvalueNetWmSyncPending, 0);
   //
   //      XSyncIntToValue(&m_xsyncvalueNetWmSync, 0);
   //
   //   }


   //    void window::__handle_pointer_enter(::wl_pointer * pwlpointer)
   //    {
   //
   //       information() << "__handle_pointer_enter";
   //
   //       //::wayland::micro::window_base::__handle_pointer_enter(pwlpointer);
   //
   //       //m_pointCursor2 = m_pointPointer;
   //
   //    }
   //
   //
   //    void window::__handle_pointer_motion(::wl_pointer * pwlpointer, ::u32 millis)
   //    {
   //
   //       //m_pwlpointer = pwlpointer;
   //
   //       //::wayland::micro::window_base::__handle_pointer_motion(pwlpointer, millis);
   //
   //       //m_pointCursor2 = m_pointPointer;
   //
   //       auto pwindow = m_pwindow;
   //
   //       if(::is_set(pwindow))
   //       {
   //
   //          auto pmouse = create_newø<::message::mouse>();
   //
   //          pmouse->m_operatingsystemwindow = this->operating_system_window();
   //
   //          pmouse->m_pwindow = this;
   //
   //          pmouse->m_emessage = e_message_mouse_move;
   //
   //          pmouse->m_pointHost = m_pointCursor2;
   //
   //          pmouse->m_pointAbsolute = m_pointCursor2;
   //
   //          pmouse->m_time.m_iSecond = millis / 1_k;
   //
   //          pmouse->m_time.m_iNanosecond = (millis % 1_k) * 1_M;
   //
   //          //pwindow->message_handler(pmouse);
   //
   //          //wayland_windowing()->post_ui_message(pmouse);
   //
   //          pwindow->message_handler(pmouse);
   //
   //       }
   //
   //    }
   //
   //
   //    void window::__handle_pointer_leave(::wl_pointer * pwlpointer, ::windowing_gtk3::window * pwaylandwindowLeave)
   //    {
   //
   //       ::string strType = ::type(m_pwindow->puserinteraction).name();
   //
   //       information()
   //
   //          << "__handle_pointer_leave";
   //
   //       //m_pwlpointer = pwlpointer;
   //
   // //            if (msg.oswindow)
   // //            {
   // //
   // //               ::minimum(m_pointCursor.x);
   // //
   // //               ::minimum(m_pointCursor.y);
   // //
   // //
   // //               if(e.xcrossing.mode == NotifyUngrab)
   // //               {
   // //
   // //                  information() << "X11 LeaveNotify NotifyUngrab";
   // //
   // //               }
   // //
   // ////            if(e.xcrossing.mode == NotifyUngrab)
   // ////            {
   // ////
   // ////  //             MESSAGE msgCaptureChanged;
   // ////
   // //////               msgCaptureChanged.oswindow = m_pwindowCapture;
   // ////               msg.id() = e_message_capture_changed;
   // ////               msg.wParam = 0;
   // ////               msg.lParam = (lparam) (oswindow) (msg.oswindow == m_pwindowCapture ? nullptr : m_pwindowCapture.m_p);
   // ////               msg.time = e.xcrossing.time;
   // ////
   // ////               post_ui_message(msg);
   // ////
   // ////            }
   //
   //
   // //
   //
   //       ::minimum(m_pointCursor2.x);
   //
   //       ::minimum(m_pointCursor2.y);
   //
   // //      MESSAGE msg;
   // //      msg.oswindow = ::is_set(pwaylandwindowLeave) ? pwaylandwindowLeave : this;
   // //      msg.id() = e_message_mouse_leave;
   // //      msg.wParam = 0;
   // //      msg.lParam = 0;
   // //      //   msg.time = e.xcrossing.time;
   // //      msg.time = 0;
   // //
   // //      wayland_windowing()->post_ui_message(msg);
   //
   //       auto pmouse = create_newø<::message::mouse>();
   //
   //       pmouse->m_pacmewindowingwindow = ::is_set(pwaylandwindowLeave) ? pwaylandwindowLeave : this;
   //
   //       pmouse->m_pwindow = pmouse->m_pacmewindowingwindow;
   //
   //       pmouse->m_emessage = e_message_mouse_leave;
   //
   //       pmouse->m_pointHost = m_pointCursor2;
   //
   //       pmouse->m_pointAbsolute = m_pointCursor2;
   //
   //       //pmouse->m_time.m_iSecond = millis / 1_k;
   //
   //       //pmouse->m_time.m_iNanosecond = (millis % 1_k) * 1_M;
   //
   //       //msg.wParam = 0;
   //
   //       //msg.lParam = make_int(e.xbutton.x_root, e.xbutton.y_root);
   //
   //       //post_ui_message(msg);
   //       //wayland_windowing()->post_ui_message(pmouse);
   //
   //       m_pwindow->message_handler(pmouse);
   //
   // //            }
   //
   //    }
   //
   //
   //    void window::__handle_pointer_button(::wl_pointer * pwlpointer, ::u32 linux_button, ::u32 pressed, ::u32 millis)
   //    {
   //
   //       //::string strType = ::type(m_pwindow->puserinteraction).name();
   //
   //       //m_pwlpointer = pwlpointer;
   //
   //       enum_message emessage = e_message_undefined;
   //
   //       //msg.id() = e_message_mouse_wheel;
   //
   //       //post_ui_message(pmouse);
   //
   //       bool bRet = true;
   //
   //       //msg.time = e.xbutton.time;
   //
   //       int Δ = 0;
   //
   //       if (pressed == WL_POINTER_BUTTON_STATE_PRESSED)
   //       {
   //
   //          ::i32_point m_pointWindowDragStart;
   //
   //          if (linux_button == BTN_LEFT)
   //          {
   //
   //             information() << "LeftButtonDown";
   //
   //             emessage = e_message_left_button_down;
   //
   //          }
   //          else if (linux_button == BTN_MIDDLE)
   //          {
   //
   //             emessage = e_message_middle_button_down;
   //
   //          }
   //          else if (linux_button == BTN_RIGHT)
   //          {
   //
   //             emessage = e_message_right_button_down;
   //
   //          }
   //          else if (linux_button == BTN_GEAR_DOWN)
   //          {
   //
   //             Δ = 120;
   //
   //          }
   //          else if (linux_button == BTN_GEAR_UP)
   //          {
   //
   //             Δ = -120;
   //
   //          }
   //          else
   //          {
   //
   //             bRet = false;
   //
   //          }
   //
   //       }
   //       else if (pressed == WL_POINTER_BUTTON_STATE_RELEASED)
   //       {
   //
   //          if (linux_button == BTN_LEFT)
   //          {
   //
   //             information()
   //                << "LeftButtonUp";
   //
   //             emessage = e_message_left_button_up;
   //
   //          }
   //          else if (linux_button == BTN_MIDDLE)
   //          {
   //
   //             emessage = e_message_middle_button_up;
   //
   //          }
   //          else if (linux_button == BTN_RIGHT)
   //          {
   //
   //             emessage = e_message_right_button_up;
   //
   //          }
   //          else
   //          {
   //
   //             bRet = false;
   //
   //          }
   //
   //       }
   //       else
   //       {
   //
   //          bRet = false;
   //
   //       }
   //
   //       //m_pointCursor2 = m_pointPointer;
   //
   // //      MESSAGE msg;
   // //
   // //      msg.oswindow = this;
   // //
   // //      msg.oswindow->set_cursor_position(m_pointCursor);
   //
   //
   //
   // //      int l = msg.oswindow->puserinteraction->layout().sketch().m_point.x;
   // //      int t = msg.oswindow->puserinteraction->layout().sketch().m_point.y;
   // //      int w = msg.oswindow->puserinteraction->layout().sketch().m_size.cx;
   // //      int h = msg.oswindow->puserinteraction->layout().sketch().m_size.cy;
   // //
   // //      ::i32_rectangle r;
   // //
   // //      window_rectangle(msg.oswindow, &r);
   // //
   // //      int l1 = r.left;
   // //      int t1 = r.top;
   // //      int w1 = r.width();
   // //      int h1 = r.height();
   //
   //       if (Δ != 0)
   //       {
   //
   //          auto pmousewheel = create_newø<::message::mouse_wheel>();
   //
   //          pmousewheel->m_operatingsystemwindow = this->operating_system_window();
   //
   //          pmousewheel->m_pwindow = this;
   //
   //          pmousewheel->id() = e_message_mouse_wheel;
   //
   //          //msg.wParam = make_int(0, iDelta);
   //
   //          //msg.lParam = make_int(e.xbutton.x_root, e.xbutton.y_root);
   //
   //          pmousewheel->m_Δ = Δ;
   //
   //          pmousewheel->m_pointHost = m_pointCursor2;
   //
   //          pmousewheel->m_pointAbsolute = m_pointCursor2;
   //
   //          pmousewheel->m_time.m_iSecond = millis / 1_k;
   //
   //          pmousewheel->m_time.m_iNanosecond = (millis % 1_k) * 1_M;
   //
   //          //wayland_windowing()->post_ui_message(pmousewheel);
   //
   //          m_pwindow->message_handler(pmousewheel);
   //
   //       }
   //       else if (bRet)
   //       {
   //
   //          auto pmouse = create_newø<::message::mouse>();
   //
   //          pmouse->m_operatingsystemwindow = this->operating_system_window();
   //
   //          pmouse->m_pwindow = this;
   //
   //          pmouse->m_emessage = emessage;
   //
   //          pmouse->m_pointHost = m_pointCursor2;
   //
   //          pmouse->m_pointAbsolute = m_pointCursor2;
   //
   //          pmouse->m_time.m_iSecond = millis / 1_k;
   //
   //          pmouse->m_time.m_iNanosecond = (millis % 1_k) * 1_M;
   //
   //          //msg.wParam = 0;
   //
   //          //msg.lParam = make_int(e.xbutton.x_root, e.xbutton.y_root);
   //
   //          //post_ui_message(msg);
   //          //wayland_windowing()->post_ui_message(pmouse);
   //
   //          m_pwindow->message_handler(pmouse);
   //
   //       }
   //
   //    }
   // //
   // //
   // //   void window::__defer_update_wayland_buffer()
   // //   {
   // //
   // //      if(m_uLastConfigureSerial && m_waylandbuffer.m_size != m_sizeWindow)
   // //      {
   // //
   // //         auto pdisplaywayaland = dynamic_cast < ::windowing_gtk3::display * > (m_pdisplay.m_p);
   // //
   // //         pdisplaywayaland->destroy_wayland_buffer(m_waylandbuffer);
   // //
   // //         pdisplaywayaland->update_wayland_buffer(m_waylandbuffer, m_sizeWindow);
   // //
   // //         //wl_surface_attach(m_pwlsurface, m_waylandbuffer.m_pwlbuffer, 0, 0);
   // //
   // //         //m_pwindow->puserinteraction->set_need_redraw();
   // //
   // //         //m_pwindow->puserinteraction->post_redraw();
   // //
   // //      }
   // //      //wl_surface_damage(surface, 0, 0, WIDTH, HEIGHT);
   // //      //wl_surface_commit(m_pwlsurface);
   // //
   // //   }
   // //
   // //
   // //   void window::__defer_xdg_surface_ack_configure()
   // //   {
   // //
   // //      if(m_uLastAckSerial < m_uLastConfigureSerial)
   // //      {
   // //
   // //         m_uLastAckSerial = m_uLastConfigureSerial;
   // //
   // //         xdg_surface_ack_configure(m_pxdgsurface, m_uLastAckSerial);
   // //
   // //         ::string strType = ::type(m_pwindow->puserinteraction).name();
   // //
   // //         information()
   // //
   // //            << "xdg_surface_ack_configure : " << m_uLastAckSerial;
   // //
   // //      }
   // //
   // //   }
   // //
   // //
   // //   void window::__handle_xdg_surface_configure(::u32 serial)
   // //   {
   // //
   // //      ::string strType = ::type(m_pwindow->puserinteraction).name();
   // //
   // //      information()
   // //
   // //         << "__handle_xdg_surface_configure : " << serial;
   // //
   // //      if(!m_bXdgInitialConfigure)
   // //      {
   // //
   // //         m_bXdgInitialConfigure = true;
   // //
   // //      }
   // //
   // //      m_uLastConfigureSerial = serial;
   // //
   // //      auto pwindow = m_pwindow;
   // //
   // //      if(pwindow)
   // //      {
   // //
   // //         auto puserinteraction = m_pwindow->puserinteraction;
   // //
   // //         if(puserinteraction)
   // //         {
   // //
   // //            puserinteraction->set_need_redraw();
   // //
   // //            puserinteraction->post_redraw();
   // //
   // //         }
   // //
   // //      }
   // //
   // ////
   // ////
   // ////      if(m_bFirstConfigure)
   // ////      {
   // ////
   // ////         m_bFirstConfigure = false;
   // ////
   // ////         __continue_initialization_after_configure();
   // ////
   // ////      }
   // //
   // //   }
   //
   //
   //    void window::__handle_xdg_toplevel_configure(int width, int height, ::wl_array * pwlarrayState)
   //    {
   //
   // //      ::string strType = ::type(m_pwindow->puserinteraction).name();
   // //
   // //      ::i32_size size(width, height);
   // //
   // //      information()
   // //
   // //         << "__handle_xdg_toplevel_configure input size : " << size;
   // //
   // //      if(size.cx > 0)
   // //      {
   // //
   // //         m_sizeWindow.cx = size.cx;
   // //
   // //      }
   // //
   // //      if(size.cy > 0)
   // //      {
   // //
   // //         m_sizeWindow.cy = size.cy;
   // //
   // //      }
   // //
   // //      m_sizeConfigure = m_sizeWindow;
   //
   //       ::wayland::micro::window_base::__handle_xdg_toplevel_configure(width, height, pwlarrayState);
   //
   //       information()
   //
   //          << "__handle_xdg_toplevel_configure effective size : " << m_sizeWindow;
   //
   //       if (pwlarrayState->size == 0)
   //       {
   //
   //          information()
   //
   //             << "pwlarrayState is EMPTY";
   //
   //       }
   //       else
   //       {
   //
   //          if (::wayland::micro::xdg_toplevel_state_array_contains(pwlarrayState, XDG_TOPLEVEL_STATE_MAXIMIZED))
   //          {
   //
   //             information() << "pwlarrayState contains XDG_TOPLEVEL_STATE_MAXIMIZED";
   //
   //          }
   //
   //          if (::wayland::micro::xdg_toplevel_state_array_contains(pwlarrayState, XDG_TOPLEVEL_STATE_FULLSCREEN))
   //          {
   //
   //             information() << "pwlarrayState contains XDG_TOPLEVEL_STATE_FULLSCREEN";
   //
   //          }
   //
   //          if (::wayland::micro::xdg_toplevel_state_array_contains(pwlarrayState, XDG_TOPLEVEL_STATE_ACTIVATED))
   //          {
   //
   //             information() << "pwlarrayState contains XDG_TOPLEVEL_STATE_ACTIVATED";
   //
   //             if (m_pwindow->puserinteraction->const_layout().window().display() == ::e_display_iconic)
   //             {
   //
   //                ::string strType = ::type(m_pwindow->puserinteraction).name();
   //
   //                information() << "Window was iconic type : " << strType;
   //
   //                if (::wayland::micro::xdg_toplevel_state_array_contains(pwlarrayState, XDG_TOPLEVEL_STATE_MAXIMIZED))
   //                {
   //
   //                   m_pwindow->puserinteraction->display(::e_display_zoomed);
   //
   //                }
   //                else if (::wayland::micro::xdg_toplevel_state_array_contains(pwlarrayState, XDG_TOPLEVEL_STATE_FULLSCREEN))
   //                {
   //
   //                   m_pwindow->puserinteraction->display(::e_display_full_screen);
   //
   //                }
   //                else
   //                {
   //
   //                   m_pwindow->puserinteraction->display(::e_display_normal);
   //
   //                }
   //
   //             }
   //
   //          }
   //
   //       }
   //
   //       m_pwindow->puserinteraction->set_size(m_sizeWindow);
   //
   //    }
   //
   //
   //    void window::_on_simple_key_message(::user::e_key ekey, ::enum_message emessage)
   //    {
   //
   //       // TODO when do we get WL_KEYBOARD_KEY_STATE_REPEAT?
   //       if (ekey != ::user::e_key_none)
   //       {
   //
   //          auto pkey = create_newø<::message::key>();
   //
   //          pkey->
   //             m_pacmewindowingwindow = this;
   //
   //          pkey->
   //             m_pwindow = this;
   //
   //          pkey->
   //             m_ekey = ekey;
   //
   //          if (emessage == e_message_key_down)
   //          {
   //
   //             pkey->
   //                id() = e_message_key_down;
   //
   //             information()
   //
   //                << "e_message_key_down";
   //
   //          }
   //          else
   //          {
   //
   //             pkey->
   //                id() = e_message_key_up;
   //
   // //information() << "e_message_key_up : " << (iptr) ekey;
   //
   //             information()
   //
   //                << "e_message_key_up";
   //
   //          }
   //
   //          m_pwindow->
   //             message_handler(pkey);
   //
   //       }
   //
   //    }

   //
   //    void window::_on_text_composition(const ::scoped_string & scopedstrText)
   //    {
   //
   //    //Wayland_data_device_set_serial(input->data_device, serial);
   //
   //    auto pkey = create_newø<::message::key>();
   //
   //    pkey->
   //    m_pacmewindowingwindow = this;
   //
   //    pkey->
   //    m_pwindow = this;
   //
   //    pkey->
   //    id() = e_message_text_composition;
   //
   //    pkey->
   //    m_strText = scopedstrText;
   //
   //    information()
   //
   //    << "e_message_text_composition";
   //
   //    m_pwindow->
   //    message_handler(pkey);
   //
   // }


   bool window::defer_perform_entire_reposition_process(::user::mouse* pmouse)
   {

      //      return _perform_entire_reposition_process();
      return false;

   }


   //      //windowing()->windowing_post([this]()
   //        //                          {
   //
   //      auto pxdgtoplevel = m_pxdgtoplevel;
   //
   //      if(::is_set(pxdgtoplevel))
   //      {
   //
   //         auto pwlseat = wayland_display()->m_pwlseat;
   //
   //         auto uSerial = wayland_display()->m_uLastButtonSerial;
   //
   //         xdg_toplevel_move(pxdgtoplevel, pwlseat, uSerial);
   //
   //      }
   //
   //          //                        });
   ////      while (wl_display_dispatch(wayland_display()->m_pwldisplay) != -1)
   ////      {
   ////
   ////
   ////      }
   //
   //      return true;
   //
   //   }
   //
   //
   bool window::defer_perform_entire_resizing_process(const ::experience::e_frame & eframeSizing, ::user::mouse* pmouse)
   {

      //return _perform_entire_resizing_process(eframeSizing);
      return false;

   }


   //      xdg_toplevel_resize_edge resizeedge = XDG_TOPLEVEL_RESIZE_EDGE_NONE;
   //
   //      ::copy(&resizeedge, &eframeSizing);
   //
   //      if(resizeedge == XDG_TOPLEVEL_RESIZE_EDGE_NONE)
   //      {
   //
   //         return true;
   //
   //      }
   //
   //      information() << "defer_perform_entire_resizing_process resizeedge : " << (::iptr) resizeedge;
   //
   //      //windowing()->windowing_post([this, resizeedge]()
   //        //                          {
   //
   //       if(::is_set(m_pxdgtoplevel))
   //       {
   //
   //          m_resizeedge = resizeedge;
   //
   //          xdg_toplevel_resize(
   //             m_pxdgtoplevel,
   //             wayland_display()->m_pwlseat,
   //             wayland_display()->m_uLastButtonSerial,
   //             resizeedge);
   //
   //          //});
   //       }
   //
   //      return true;
   //
   //   }


   void window::final_mouse_message_handling(::message::mouse* pmouse)
   {

      ::windowing::window::final_mouse_message_handling(pmouse);

      //      if(::is_null(pmouse))
      //      {
      //
      //         return;
      //
      //      }
      //
      //      try
      //      {
      //
      //         if(pmouse->m_pcursor)
      //         {
      //
      //            windowing()->aaa_set_mouse_cursor(pmouse->m_pcursor);
      //
      //         }
      //         else
      //         {
      //
      //            windowing()->aaa_set_mouse_cursor(get_mouse_cursor());
      //
      //         }
      //
      //      }
      //      catch(...)
      //      {
      //
      //      }

   }


   //
   // void window::__handle_keyboard_enter(::wl_keyboard *pwlkeyboard, uint32_t serial, ::wl_array *pwlarrayKeys)
   // {
   //
   //    information() << "__handle_keyboard_enter";
   //
   //    ::wayland::micro::window_base::__handle_keyboard_enter(pwlkeyboard, serial, pwlarrayKeys);
   //
   // }
   //
   //
   // void window::__handle_keyboard_leave(::wl_keyboard *pwlkeyboard, uint32_t serial)
   // {
   //
   //    information() << "__handle_keyboard_leave";
   //
   //    ::wayland::micro::window_base::__handle_keyboard_leave(pwlkeyboard, serial);
   //
   // }


   //   void window::__handle_keyboard_key(::wl_keyboard *pwlkeyboard, uint32_t serial, uint32_t time, uint32_t key, uint32_t pressed)
   //   {
   //
   //      if (key < ARRAY_SIZE(xfree86_key_table2))
   //      {
   //
   //         auto ekey = xfree86_key_table2[key];
   //
   //         // TODO when do we get WL_KEYBOARD_KEY_STATE_REPEAT?
   //         if (ekey != ::user::e_key_none)
   //         {
   //
   //            auto pkey = create_newø<::message::key>();
   //
   //            pkey->m_operatingsystemwindow = this->operating_system_window();
   //
   //            pkey->m_pwindow = this;
   //
   //            pkey->m_ekey = ekey;
   //
   //            if(pressed == WL_KEYBOARD_KEY_STATE_PRESSED)
   //            {
   //
   //               pkey->m_emessage = e_message_key_down;
   //
   //               information() << "e_message_key_down";
   //
   //            }
   //            else
   //            {
   //
   //               pkey->m_emessage = e_message_key_up;
   //
   //               //information() << "e_message_key_up : " << (iptr) ekey;
   //
   //               information() << "e_message_key_up";
   //
   //            }
   //
   //            m_pwindow->message_handler(pkey);
   //
   //         }
   //
   //      }
   //
   //      ::pointer < ::windowing_gtk3::keyboard > pkeyboard = windowing()->keyboard();
   //
   //      if (!pkeyboard->m_pxkbstate)
   //      {
   //
   //         return;
   //
   //      }
   //
   //      const xkb_keysym_t *syms = nullptr;
   //
   //      // TODO can this happen?
   //      if (::xkb_state_key_get_syms(pkeyboard->m_pxkbstate, key + 8, &syms) != 1)
   //      {
   //
   //         return;
   //
   //      }
   //
   //      if (pressed)
   //      {
   //
   //         char text[8];
   //
   //         auto size = ::xkb_keysym_to_utf8(syms[0], text, sizeof text);
   //
   //         if (size > 0)
   //         {
   //
   //            text[size] = 0;
   //
   //            //Wayland_data_device_set_serial(input->data_device, serial);
   //
   //            auto pkey = create_newø<::message::key>();
   //
   //            pkey->m_operatingsystemwindow = this->operating_system_window();
   //
   //            pkey->m_pwindow = this;
   //
   //            pkey->m_emessage = e_message_text_composition;
   //
   //            pkey->m_strText = text;
   //
   //            information() << "e_message_text_composition";
   //
   //            m_pwindow->message_handler(pkey);
   //
   //         }
   //
   //      }
   //
   //   }
   //
   //
   //   void window::__handle_keyboard_modifiers(::wl_keyboard *keyboard, uint32_t serial, uint32_t mods_depressed, uint32_t mods_latched, uint32_t mods_locked, uint32_t group)
   //   {
   //
   //      ::pointer < ::windowing_gtk3::keyboard > pkeyboard = windowing()->keyboard();
   //
   //      if (!pkeyboard->m_pxkbstate)
   //      {
   //
   //         return;
   //
   //      }
   //
   //      ::xkb_state_update_mask(pkeyboard->m_pxkbstate, mods_depressed, mods_latched, mods_locked, 0, 0, group);
   //
   //   }


   void window::_on_windowing_close_window()
   {

      ::windowing::window::_on_windowing_close_window();

   }


   // ::particle * window::get_interface_client_particle() // m_pwindow->puserinteraction
   // {
   //
   //    if(::is_null(m_pwindow))
   //    {
   //
   //       return nullptr;
   //
   //    }
   //
   //    return m_pwindow->puserinteraction;
   //
   // }
   //virtual void set_window_width(int iWidth) = 0; // m_sizeWindow.cx
   //virtual void set_window_height(int iHeight) = 0; // m_sizeWindow.cy
   //virtual ::i32_size get_window_size() = 0; // m_sizeWindow
   // void window::set_interface_client_size(const ::i32_size & sizeWindow) // set_size
   // {
   //
   //    m_pwindow->puserinteraction->set_size(sizeWindow);
   //
   // }
   //
   //
   // bool window::is_window_stored_iconic() // m_pwindow->puserinteraction->const_layout().window().display() == e_display_iconic
   // {
   //
   //    return m_pwindow->puserinteraction->const_layout().window().display() == e_display_iconic;
   //
   // }
   //
   //
   // void window::window_maximize() // m_pwindow->puserinteraction->display(::e_display_zoomed);
   // {
   //
   //    m_pwindow->puserinteraction->display(::e_display_zoomed);
   //
   // }
   //
   //
   // void window::window_full_screen() // m_pwindow->puserinteraction->display(::e_display_full_screen);
   // {
   //
   //    m_pwindow->puserinteraction->display(::e_display_full_screen);
   //
   // }
   //
   //
   // void window::window_restore() // m_pwindow->puserinteraction->display(::e_display_normal);
   // {
   //
   //    m_pwindow->puserinteraction->display(::e_display_normal);
   //
   // }
   //


   void window::window_restore()
   {

      if (gtk_window_is_maximized(GTK_WINDOW(m_pgtkwidget)))
      {

         information() << "window::window_restore window is maximized, going to unmaximize it";

         gtk_window_unmaximize(GTK_WINDOW(m_pgtkwidget));

      }

   }


   void window::window_minimize()
   {

      auto pgdkwindow = gtk_widget_get_window(m_pgtkwidget);

      auto state = gdk_window_get_state(pgdkwindow);

      if (!(state & GDK_WINDOW_STATE_ICONIFIED))
      {

         information() << "window::window_minimize window is not iconified, going to iconify it";

         gtk_window_iconify(GTK_WINDOW(m_pgtkwidget));

      }

   }


   void window::window_maximize()
   {

      if (gtk_window_is_maximized(GTK_WINDOW(m_pgtkwidget)))
      {

         information() << "window::window_maximize window is not maximized, going to maximize it";

         gtk_window_maximize(GTK_WINDOW(m_pgtkwidget));

      }

   }









   void window::_on_configure()
   {

      if (m_pacmeuserinteraction && !user_interaction())
      {
         ::gtk3::acme::windowing::window::_on_configure();
         return;
      }

      if (windowing_bias() == ::windowing::e_bias_linux_mint_x_cinnamon_22_1)
      {

         __on_configure_linux_mint_x_cinnamon();

      }
      else
      {

         __on_configure_default();

      }

   }


   void window::__on_configure_default()
   {

      auto r = get_window_rectangle();

      information() << "gtk3::acme::windowing::window::_on_configure_default " << r;

      _017_on_window_configure_immediate(r.left, r.top, r.width(), r.height());

      // _set_configure_unlocked_timer();

      _017_on_window_configure_delayed(r.left, r.top, r.width(), r.height());

   }


   void window::__on_configure_linux_mint_x_cinnamon()
   {

      auto r = get_window_rectangle();

      information() << "gtk3::acme::windowing::window::__on_configure_linux_mint_x_cinnamon " << r;

      bool __bStillTryingToSetGeometry = false;

      if (__m_iAttemptToSetSize < 8)
      {

         if (__m_rectangleRequest.size() != r.size())
         {

            information() << "gtk3::acme::windowing::window::__on_configure_linux_mint_x_cinnamon request_size " << __m_rectangleRequest.size();

            __m_iAttemptToSetSize++;

            gtk_window_resize(GTK_WINDOW(m_pgtkwidget), __m_rectangleRequest.width(), __m_rectangleRequest.height());

            __bStillTryingToSetGeometry = true;

         }

      }

      if (__m_iAttemptToSetPosition < 8)
      {

         if (__m_rectangleRequest.top_left() != r.top_left())
         {

            information() << "gtk3::acme::windowing::window::__on_configure_linux_mint_x_cinnamon request_position " << __m_rectangleRequest.
               top_left();

            __m_iAttemptToSetPosition++;

            gtk_window_move(GTK_WINDOW(m_pgtkwidget), __m_rectangleRequest.left, __m_rectangleRequest.top);

            __bStillTryingToSetGeometry = true;

         }

      }

      if (!__bStillTryingToSetGeometry)
      {

         _017_on_window_configure_immediate(r.left, r.top, r.width(), r.height());

         // _set_configure_unlocked_timer();

         _017_on_window_configure_delayed(r.left, r.top, r.width(), r.height());

      }

   }


   void window::_on_map_window()
   {

      ::cast<::user::interaction> puserinteraction = m_pacmeuserinteraction;

      if (puserinteraction)
      {

         puserinteraction->call_route_message(::user::e_message_show_window, 1);

      }

   }


   void window::_on_unmap_window()
   {

      ::cast<::user::interaction> puserinteraction = m_pacmeuserinteraction;

      if (puserinteraction)
      {

         puserinteraction->post_message(::user::e_message_show_window, 0);

      }

   }


   void window::post(const ::procedure& procedure)
   {

      main_post(procedure);

   }


   void window::switch_to_this_window(bool b)
   {

      main_send([this]()
      {


         gtk_window_present(GTK_WINDOW(m_pgtkwidget));

      });

   }


   ::i64 window::_001GetTopLeftWeightedOccludedOpaqueArea()
   {

      if (m_bActiveWindow)
      {

         return 0;

      }
      else
      {

         return m_sizeWindow.area() * 1024;

      }


   }


} // namespace windowing_gtk3
