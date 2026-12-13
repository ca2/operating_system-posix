//
// Created by camilo on 2024-05-26 22:03 <3ThomasBorregaardSorensen!!
//
#include "platform.h"
#include <memory>
#include "display.h"
#include "window.h"
#include "windowing.h"
#include "acme/constant/windowing2.h"
#include "acme/integrate/cairo.h"
#include "acme/nano/nano.h"
#include "acme/user/micro/user.h"
#include "acme/parallelization/manual_reset_happening.h"
#include "acme/platform/application.h"
#include "acme/platform/node.h"
#include "acme/platform/system.h"
//#include <X11/Xatom.h>
//#include <xkbcommon/xkbcommon.h>
//#include <X11/XKBlib.h>
//#include <X11/Xutil.h>
#include "gdk_gdk.h"
#include "acme/handler/request.h"
#include "acme/operating_system/summary.h"
#include "acme/parallelization/synchronous_lock.h"
#include "gnome_library/file.h"
#define GDK_SURFACE_EDGE_NONE ((GdkSurfaceEdge)-1)
#include <gtk/gtk.h>
#include <gio/gio.h>

#if defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__)
void load_bsd_x11_session_environment(const char *session_process);
#endif

bool gtk3_is_session_dbus_available();

// bool gtk_is_session_dbus_available()
// {
//    GError *error = NULL;
//    GDBusConnection *connection =
//        g_bus_get_sync(G_BUS_TYPE_SESSION, NULL, &error);
//
//    if (connection != NULL)
//    {
//       g_object_unref(connection);
//       return true;
//    }
//
//    if (error != NULL)
//    {
//       g_printerr("Failed to connect to session bus: %s\n", error->message);
//       g_error_free(error);
//    }
//
//    return false;
// }

namespace gtk3
{


   namespace acme
   {


      namespace windowing
      {


         static bool is_platform_option(const ::scoped_string & scopedstr)
         {

            return scopedstr.begins( "--trace-level=");

         }


         bool g_bGtkInit = false;


         void defer_init_gtk()
         {

            if (g_bGtkInit)
            {

               return;

            }

#if defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__)
            load_bsd_x11_session_environment("xfce4-session");
#endif
            gtk_init(nullptr, nullptr);

            g_bGtkInit = true;

         }


         cairo_surface_t* get_cairo_surface_from_pixbuf(GdkPixbuf* pixbuf)
         {
            int width, height, stride;
            cairo_format_t format;
            guchar* pixels;
            cairo_surface_t* surface;

            // Get pixbuf properties
            width = gdk_pixbuf_get_width(pixbuf);
            height = gdk_pixbuf_get_height(pixbuf);
            stride = gdk_pixbuf_get_rowstride(pixbuf);
            pixels = gdk_pixbuf_get_pixels(pixbuf);

            // Determine the format (assuming GdkPixbuf uses 8 bits per channel and alpha)
            if (gdk_pixbuf_get_has_alpha(pixbuf))
            {
               format = CAIRO_FORMAT_ARGB32;
            }
            else
            {
               format = CAIRO_FORMAT_RGB24;
            }

            // Create a Cairo image surface from pixbuf pixel data
            surface = cairo_image_surface_create_for_data(
               pixels, // Pixel data from GdkPixbuf
               format, // Cairo format (ARGB32 or RGB24)
               width, // Width of the image
               height, // Height of the image
               stride // Stride (number of bytes per row)
            );

            if (cairo_surface_status(surface) != CAIRO_STATUS_SUCCESS)
            {
               g_warning("Error creating Cairo surface from GdkPixbuf");
               return NULL;
            }

            return surface;
         }


         // Sample JPEG data in memory (you would typically load this from a file or network)
         //const unsigned char jpeg_data[] = { /* ... your JPEG data here ... */ };
         //gsize jpeg_data_size = sizeof(jpeg_data);
         cairo_surface_t* cairo_surface_from_file_in_memory(const void* p, memsize size)
         {
            // Load JPEG image from memory into GdkPixbuf
            GdkPixbufLoader* loader = gdk_pixbuf_loader_new();
            GError * pgerror = NULL;

            if (!gdk_pixbuf_loader_write(loader, (const guchar *)p, size, &pgerror))
            {
               g_printerr("Error loading image: %s\n", pgerror->message);
               g_clear_error(&pgerror);
               g_object_unref(loader);
               throw ::exception(error_failed);
            }

            gdk_pixbuf_loader_close(loader, NULL);

            // Get the GdkPixbuf from the loader
            GdkPixbuf* pixbuf = gdk_pixbuf_loader_get_pixbuf(loader);

            if (!pixbuf)
            {
               g_printerr("Failed to load image.\n");
               g_object_unref(loader);
               throw ::exception(error_failed);
            }

            auto psurface = get_cairo_surface_from_pixbuf(pixbuf);

            // Cleanup
            g_object_unref(loader);

            return psurface;

         }


         windowing::windowing()
         {


            m_pgtkapplication = nullptr;

            defer_init_gtk();


         }


         windowing::~windowing()
         {
            if (auto settings = gtk_settings_get_default())
               g_signal_handlers_disconnect_by_data(settings, this);
         }

         bool windowing::dark_mode()
         {
            return m_bGtkDarkMode.load();
         }

         void windowing::fetch_dark_mode()
         {
            // Resolve the actual CSS colors, not merely a theme name that may
            // be missing and silently fall back to GTK's default appearance.
            GtkWidget *probe = gtk_window_new(GTK_WINDOW_TOPLEVEL);
            GdkRGBA rgba = {};
            bool resolved = gtk_style_context_lookup_color(
               gtk_widget_get_style_context(probe), "theme_bg_color", &rgba);
            gtk_widget_destroy(probe);
            if (!resolved)
               return;
            auto background = argb(255, (int)(rgba.red * 255.0),
               (int)(rgba.green * 255.0), (int)(rgba.blue * 255.0));
            bool dark = background.get_luminance() <= 0.5;
            m_bGtkDarkMode.store(dark);
            set_dark_mode_time(::time::now());
            on_system_dark_mode_change(dark, background);
            information() << "GTK appearance observed: " << (dark ? "dark" : "light");
         }


         //~ ::e_status windowing::defer_initialize_windowing_system()
         //~ {

         //~ //      if (m_estatusInitializeX11 == error_not_initialized)
         //~ //      {
         //~ //
         //~ //         m_estatusInitializeX11 = initialize_windowing_system();
         //~ //
         //~ //      }
         //~ //
         //~ //      return m_estatusInitializeX11;

         //~ return ::success;

         //~ }


         void windowing::initialize_windowing()
         {

            //informationf("node_gtk3::node::x11_initialize");

            //informationf("node_gtk3::node::x11_initialize going to call x11_init_threads");

            //if (!system()->acme_windowing()->init_threads())
            //{

            ////return ::error_failed;

            //throw ::exception(error_failed);

            ////return;

            //}

            //// gdk_x11 does error handling?!?!?!
            ////XSetErrorHandler(_c_XErrorHandler);

            ////g_pmutexX11 = ___new ::pointer < ::parallelization::mutex >();

            ////return ::success;

         }


         ::windowing::enum_bias windowing::calculate_windowing_bias()
         {

            auto psummary = node()->operating_system_summary();

            auto strOperatingSystem = psummary->m_strSystem.lowered();

            auto strOperatingAmbient = psummary->m_strAmbient.lowered();

            auto iMajor = psummary->m_iMajor;

            auto iMinor = psummary->m_iMinor;

            if (strOperatingSystem == "linuxmint")
            {

               if (strOperatingAmbient == "x-cinnamon")
               {

                  if (iMajor == 22)
                  {

                     if (iMinor == 1)
                     {

                        return ::windowing::e_bias_linux_mint_x_cinnamon_22_1;

                     }
                     else
                     {

                        return ::windowing::e_bias_linux_mint_x_cinnamon_22_1;

                     }


                  }
                  else
                  {

                     return ::windowing::e_bias_linux_mint_x_cinnamon_22_1;

                  }

               }
               else
               {

                  return ::windowing::e_bias_linux_mint_x_cinnamon_22_1;

               }

            }
            else
            {

               return ::windowing::e_bias_linux_mint_x_cinnamon_22_1;

            }

         }


         void windowing::windowing_application_on_system_start()
         {

            system()->on_branch_system_from_main_thread_startup(this);

         }



         static void s_on_gtk_application_startup(GApplication *, gpointer p)
         {

            try
            {

               auto* pgtk3windowingsystem = (::gtk3::acme::windowing::windowing*)p;

               ::information() << "gtk3::acme::windowing::s_on_startup_gtk_application";

               pgtk3windowingsystem->_on_gtk_application_startup();

            }
            catch (const ::exception & e)
            {

               try { ::errorf("Unhandled ::exception in s_on_gtk_application_startup: %s", e.get_message().c_str()); } catch (...) {}

            }
            catch (...)
            {

               try { ::errorf("Unhandled unknown exception in s_on_gtk_application_startup"); } catch (...) {}

            }

         }



         static void s_on_gtk_application_activate(GtkApplication*, gpointer p)
         {

            try
            {

               auto* pgtk3windowingsystem = (::gtk3::acme::windowing::windowing *)p;

               pgtk3windowingsystem->_on_gtk_application_activate();

            }
            catch (const ::exception & e)
            {

               try { ::errorf("Unhandled ::exception in s_on_gtk_application_activate: %s", e.get_message().c_str()); } catch (...) {}

            }
            catch (...)
            {

               try { ::errorf("Unhandled unknown exception in s_on_gtk_application_activate"); } catch (...) {}

            }

         }


         static void s_on_gtk_application_open(
   GApplication * application,
   GFile       ** files,
   gint           file_count,
   const gchar  * hint,
   gpointer       p)
         {
            try
            {

               auto* pgtk4windowingsystem = (::gtk3::acme::windowing::windowing*)p;

               ::information() << "gtk4::acme::windowing::s_on_gtk_application_open";

               if (files && file_count > 0)
               {

                  auto prequest = pgtk4windowingsystem->create_newø<::request>();

                  prequest->m_ecommand = e_command_file_open;

                  for (int i = 0; i < file_count; i++)
                  {

                     auto pgfile = files[i];

                     if (pgfile)
                     {

                        auto pfileG = pgtk4windowingsystem->create_newø < ::gnome_library::file >();

                        pfileG->_attach_g_file(pgfile);

                        prequest->m_payloadFile.payload_array_reference().add(pfileG);

                     }

                  }

                  pgtk4windowingsystem->m_papplication->post_request(prequest);

               }

            }
            catch (const ::exception & e)
            {

               try { ::errorf("Unhandled ::exception in s_on_gtk_application_open: %s", e.get_message().c_str()); } catch (...) {}

            }
            catch (...)
            {

               try { ::errorf("Unhandled unknown exception in s_on_gtk_application_open"); } catch (...) {}

            }
         }


         static gboolean execute_on_main_thread(gpointer data)
         {

            auto* pprocedure = (::procedure *)data;

            try
            {

               (*pprocedure)();

            }
            catch (const ::exception & e)
            {

               try { ::errorf("Unhandled ::exception in execute_on_main_thread: %s", e.get_message().c_str()); } catch (...) {}

            }
            catch (...)
            {

               try { ::errorf("Unhandled unknown exception in execute_on_main_thread"); } catch (...) {}

            }

            try
            {

               delete pprocedure;

            }
            catch (...)
            {

            }

            return FALSE;

         }


         // Function to be run in the GTK main thread
         gboolean __g_callback(gpointer data)
         {

            auto pprocedure = (procedure *)(data);

            try
            {

               (*pprocedure)();

            }
            catch (const ::exception & e)
            {

               try { ::errorf("Unhandled ::exception in __g_callback: %s", e.get_message().c_str()); } catch (...) {}

            }
            catch (...)
            {

               try { ::errorf("Unhandled unknown exception in __g_callback"); } catch (...) {}

            }

            try
            {

               delete pprocedure;

            }
            catch (...)
            {

            }

            return FALSE; // Returning FALSE so it is only called once

         }


         void windowing::_on_gtk_application_startup()
         {

            ::g::acme::windowing::windowing::_on_gtk_application_startup();

            auto settings = gtk_settings_get_default();
            auto changed = +[](GObject *, GParamSpec *, gpointer data)
            {
               try
               {
                  auto windowing = static_cast<gtk3::acme::windowing::windowing *>(data);
                  // Run after GTK has finished applying the new stylesheet.
                  windowing->main_post([windowing]() { windowing->fetch_dark_mode(); });
               }
               catch (...)
               {
               }
            };
            g_signal_connect(settings, "notify::gtk-theme-name", G_CALLBACK(changed), this);
            g_signal_connect(settings, "notify::gtk-application-prefer-dark-theme", G_CALLBACK(changed), this);
            main_post([this]() { fetch_dark_mode(); });

            ::information() << "gtk4::acme::windowing::windowing::_on_startup_gtk_application";

            if (m_callbackOnStartupGtkApplication)
            {

               m_callbackOnStartupGtkApplication();

               return;

            }

            if (!m_bIsGtkApplicationHeld)
            {

               m_bIsGtkApplicationHeld = true;

               g_application_hold(G_APPLICATION(m_pgtkapplication));

            }

         }


         void windowing::post(const ::procedure& procedure)
         {

            //g_main_context_invoke(NULL, execute_on_main_thread, new ::procedure(procedure));

            auto pprocedure = new ::procedure(procedure);

            //// Call update_label in the GTK main thread
            g_idle_add(__g_callback, pprocedure);


         }


         // void windowing::run()
         // {
         //
         //    ::g::acme::windowing::windowing::run();
         //
         // }

         // void windowing::windowing_application_main_loop()
         // {
         //
         //    information() << "gtk3::acme::windowing::windowing::windowing_application_main_loop()";
         //
         //    //signal(SIGCHLD, SIG_IGN);
         //
         //    __task_init();
         //
         //    defer_init_gtk();
         //
         //    task::main();
         //
         // }


         void windowing::main_send(const ::procedure & procedure)
         {

            send(procedure);

         }


         void windowing::main_post(const ::procedure & procedure)
         {

            post(procedure);

         }



//          void windowing::run()
//          {
//
//             defer_init_gtk();
//
//             //system()->prepare_application();
//
//              //int main(void) {
//                  //int jid = jail_getid(".");
//                  //if (jid < 0) {
//                    //  //perror("jail_getid");
//                     // information() << "Process is not in a jail?!?";
//                  //} else {
//                    //  informationf("Process is in jail ID: %d\n", jid);
//                  //}
//                //  return 0;
//              //}
//
// 			   information() << "gtk4::acme::windowing::windowing::run";
//
//             ::string strId = application()->m_strAppId;
//
//             strId.find_replace("/", ".");
//
//             strId.find_replace("_", "-");
//
//             //gtk_init();
//
//             information() << "application id: " << strId;
//
//             ::set_main_user_thread();
//
//             //if (!g_dbus_is_address("unix:path=/tmp")) // or more properly:
//
//             int iExtraFlags = 0;
//
//             // ::string strDbusSessionBusAddress(node()->get_environment_variable("DBUS_SESSION_BUS_ADDRESS"));
//             //
//             // ::string strDbusFile;
//             //
//             // if(strDbusSessionBusAddress.begins_eat("unix:path="))
//             // {
//             //
//             //    strDbusFile = strDbusSessionBusAddress.get_word(",");
//             //
//             //    warning() <<  "D-Bus file should be: " << strDbusFile;
//             //
//             // }
//             //
//             // bool bDbusFileExists = file()->exists(strDbusFile);
//             //
//             // if(bDbusFileExists)
//             // {
//             //
//             //    information("D-Bus file exists (path=\"{}\")", strDbusFile);
//             //
//             // }
//             // else
//             // {
//             //
//             //    warning("D-Bus file doesn't exist (path=\"{}\")", strDbusFile);
//             //
//             // }
//
//             //bool bDbusSessionRunning =is_dbus_session_running();
//
//             bool bDbusSessionRunning = gtk_is_session_dbus_available();
//
//             if(bDbusSessionRunning)
//             {
//
//                //information("D-Bus session is running (dbus-daemon process found)");
//
//                information("Session D-Bus is available");
//
//             }
//             else
//             {
//
//                //warning("D-Bus session isn't running (dbus-daemon process not found)");
//
//                information("Session D-Bus is NOT available");
//
//             }
//
//             //if(!bDbusFileExists || !bDbusSessionRunning)
//             if(!bDbusSessionRunning)
//             {
//
//                warning() <<  "No D-Bus session detected — falling back to non-unique mode";
//
//                iExtraFlags = G_APPLICATION_NON_UNIQUE;
//
//             }
//
// #if GLIB_CHECK_VERSION(2,74,0)
//
//             m_pgtkapplication = gtk_application_new(strId,(GApplicationFlags)( iExtraFlags|G_APPLICATION_HANDLES_OPEN));
//
// #else
//
//             m_pgtkapplication = gtk_application_new(strId, (GApplicationFlags)( iExtraFlags|G_APPLICATION_HANDLES_OPEN));
//
// #endif
//
//             if (!m_pgtkapplication)
//             {
//
//                throw ::exception(error_failed);
//
//             }
//
//             information("connecting startup signal");
//
//             g_signal_connect(m_pgtkapplication, "startup", G_CALLBACK(s_on_startup_gtk_application), this);
//
//             information("connecting activate signal");
//
//             g_signal_connect(m_pgtkapplication, "activate", G_CALLBACK(s_on_activate_gtk_application), this);
//
//
//             // // Retrieve system settings and listen for changes in dark mode preference
//             // GtkSettings *settings = gtk_settings_get_default();
//             // //update_theme_based_on_system(settings, NULL); // Check initial state
//             // //g_signal_connect(settings, "notify::gtk-application-prefer-dark-theme", G_CALLBACK(update_theme_based_on_system), NULL);
//             //
//             // // Get the current GTK theme name (or any other available property)
//             // //gboolean b=1;
//             // g_object_set(settings, "gtk-application-prefer-dark-theme", TRUE, NULL);
//             // //g_print("Current theme: %s\n", theme_name);
//             //
//             // // Free the allocated string after use
//             // //g_free(theme_name);
//             //
//             // ///GtkSettings *settings = gtk_settings_get_default();
//             // g_object_set(settings, "gtk-enable-animations", FALSE, NULL);
//
//             //g_application_hold(G_APPLICATION(m_pgtkapplication));
//
//
//             // if(m_pacmedisplay->is_wayland())
//             // {
//             //
//             //
//             //
//             // }
//
//                         information() << "gtk4::acme::windowing::windowing::run g_application_run";
//
//             auto pplatform = ::system();
//
//             auto argc = pplatform->get_argc();
//
//             auto args = pplatform->get_args();
//
//             information() << "gtk4::acme::windowing::windowing::run argc " << argc;
//
//             if (argc <= 0)
//             {
//                g_printerr("argc <= 0\n");
//             }
//
//             if (!args)
//             {
//                g_printerr("args == NULL\n");
//             }
//             else
//             {
//                if (!args[0])
//                {
//                   g_printerr("args[0] == NULL\n");
//                }
//
//                for (int i = 0; i < argc; ++i)
//                {
//                   if (!args[i])
//                   {
//                      g_printerr("args[%d] == NULL inside argc range\n", i);
//                   }
//                   else
//                   {
//                      g_printerr("args[%d] = '%s'\n", i, args[i]);
//                   }
//                }
//             }
//
//             for(int i = 0; i <= argc; i++)
//             {
//
//                 if(!args[i])
//                 {
//
//                    information("gtk4::acme::windowing::windowing::run args[{}] = (nullptr) ", i);
//
//                 }
//                 else
//                 {
//
//                    information("gtk4::acme::windowing::windowing::run args[{}] = ({}){} ", i, (iptr)args[i], args[i]);
//
//                 }
//
//             }
//
//             //information() << "gtk4::acme::windowing::windowing::run __argc " << __argc;
//
//             //for(int i = 0; i < __argc; i++)
//             //{
//
//             //    information("gtk4::acme::windowing::windowing::run args[{}] = ({}){} ", i, (iptr)__argv[i],__argv[i]);
//
//             //}
//
//             char **filtered_args = g_new0(char *, argc + 1);
//             int filtered_argc = 0;
//
//             for (int i = 0; i < argc; ++i)
//             {
//
//                auto filtered_arg = args[i];
//
//                if (i > 0 && is_platform_option(filtered_arg))
//                   continue;
//
//                filtered_args[filtered_argc++] = filtered_arg;
//             }
//
//
//
//             g_application_run(G_APPLICATION(m_pgtkapplication), filtered_argc, filtered_args);
//
//
//             g_free(filtered_args);
//             //
//             // // //g_application_run (G_APPLICATION(m_pgtkapplication), ::system()->get_argc(), ::system()->get_args());
//             // // //aaa_x11_main();
//             // //
//             // //
//             // // while(::task_get_run())
//             // // {
//             // //
//             // //    preempt(1_s);
//             // //
//             // // }
//             // if(::system()->m_pmanualresethappeningMainLoopEnd)
//             // {
//             //
//             //    ::system()->m_pmanualresethappeningMainLoopEnd->set_happening();
//             //
//             // }
//
//
//          }


         void windowing::run()
         {

            defer_init_gtk();

            m_papplication->prepare_application();

             //int main(void) {
                 //int jid = jail_getid(".");
                 //if (jid < 0) {
                   //  //perror("jail_getid");
                    // information() << "Process is not in a jail?!?";
                 //} else {
                   //  informationf("Process is in jail ID: %d\n", jid);
                 //}
               //  return 0;
             //}

			   information() << "gtk4::acme::windowing::windowing::run";

            ::string strId = application()->m_strAppId;

            strId.find_replace("/", ".");

            strId.find_replace("_", "-");

            //gtk_init();

            information() << "application id: " << strId;

            ::set_main_user_thread();

            //if (!g_dbus_is_address("unix:path=/tmp")) // or more properly:

            int iExtraFlags = 0;

            // ::string strDbusSessionBusAddress(node()->get_environment_variable("DBUS_SESSION_BUS_ADDRESS"));
            //
            // ::string strDbusFile;
            //
            // if(strDbusSessionBusAddress.begins_eat("unix:path="))
            // {
            //
            //    strDbusFile = strDbusSessionBusAddress.get_word(",");
            //
            //    warning() <<  "D-Bus file should be: " << strDbusFile;
            //
            // }
            //
            // bool bDbusFileExists = file()->exists(strDbusFile);
            //
            // if(bDbusFileExists)
            // {
            //
            //    information("D-Bus file exists (path=\"{}\")", strDbusFile);
            //
            // }
            // else
            // {
            //
            //    warning("D-Bus file doesn't exist (path=\"{}\")", strDbusFile);
            //
            // }

            //bool bDbusSessionRunning =is_dbus_session_running();

            bool bDbusSessionRunning = gtk3_is_session_dbus_available();

            if(bDbusSessionRunning)
            {

               //information("D-Bus session is running (dbus-daemon process found)");

               information("Session D-Bus is available");

            }
            else
            {

               //warning("D-Bus session isn't running (dbus-daemon process not found)");

               information("Session D-Bus is NOT available");

            }

            //if(!bDbusFileExists || !bDbusSessionRunning)
            if (m_papplication->payload("independent_application_instance").is_true())
            {

               iExtraFlags = G_APPLICATION_NON_UNIQUE;

            }
            else if (!bDbusSessionRunning)
            {

               warning() <<  "No D-Bus session detected — falling back to non-unique mode";

               iExtraFlags = G_APPLICATION_NON_UNIQUE;

            }

#if GLIB_CHECK_VERSION(2,74,0)

            m_pgtkapplication = gtk_application_new(strId,(GApplicationFlags)( iExtraFlags|G_APPLICATION_HANDLES_OPEN));

#else

            m_pgtkapplication = gtk_application_new(strId, (GApplicationFlags)( iExtraFlags|G_APPLICATION_HANDLES_OPEN));

#endif

            if (!m_pgtkapplication)
            {

               throw ::exception(error_failed);

            }

            g_signal_connect(m_pgtkapplication, "startup", G_CALLBACK(s_on_gtk_application_startup), this);

            g_signal_connect(m_pgtkapplication, "activate", G_CALLBACK(s_on_gtk_application_activate), this);

            g_signal_connect(m_pgtkapplication, "open", G_CALLBACK(s_on_gtk_application_open), this);

            // // Retrieve system settings and listen for changes in dark mode preference
            // GtkSettings *settings = gtk_settings_get_default();
            // //update_theme_based_on_system(settings, NULL); // Check initial state
            // //g_signal_connect(settings, "notify::gtk-application-prefer-dark-theme", G_CALLBACK(update_theme_based_on_system), NULL);
            //
            // // Get the current GTK theme name (or any other available property)
            // //gboolean b=1;
            // g_object_set(settings, "gtk-application-prefer-dark-theme", TRUE, NULL);
            // //g_print("Current theme: %s\n", theme_name);
            //
            // // Free the allocated string after use
            // //g_free(theme_name);
            //
            // ///GtkSettings *settings = gtk_settings_get_default();
            // g_object_set(settings, "gtk-enable-animations", FALSE, NULL);

            // g_application_hold(G_APPLICATION(m_pgtkapplication));

            // if(m_pdisplay->is_wayland())
            // {
            //
            //
            //
            // }

            information() << "gtk4::acme::windowing::windowing::run g_application_run";

            auto pplatform = ::system();

            auto argc = pplatform->get_argc();

            auto args = pplatform->get_args();

            information() << "gtk4::acme::windowing::windowing::run argc " << argc;

            if (argc <= 0)
            {
               g_printerr("argc <= 0\n");
            }

            if (!args)
            {
               g_printerr("args == NULL\n");
            }
            else
            {
               if (!args[0])
               {
                  g_printerr("args[0] == NULL\n");
               }

               for (int i = 0; i < argc; ++i)
               {
                  if (!args[i])
                  {
                     g_printerr("args[%d] == NULL inside argc range\n", i);
                  }
                  else
                  {
                     g_printerr("args[%d] = '%s'\n", i, args[i]);
                  }
               }
            }

            for(int i = 0; i <= argc; i++)
            {

                if(!args[i])
                {

                   information("gtk4::acme::windowing::windowing::run args[{}] = (nullptr) ", i);

                }
                else
                {

                   information("gtk4::acme::windowing::windowing::run args[{}] = ({}){} ", i, (iptr)args[i], args[i]);

                }

            }

            //information() << "gtk4::acme::windowing::windowing::run __argc " << __argc;

            //for(int i = 0; i < __argc; i++)
            //{

            //    information("gtk4::acme::windowing::windowing::run args[{}] = ({}){} ", i, (iptr)__argv[i],__argv[i]);

            //}

            char **filtered_args = g_new0(char *, argc + 1);
            int filtered_argc = 0;
            // Applications that parse their own options still receive the original ca2 arguments.
            bool bApplicationHandlesCommandLine = m_papplication->payload("application_handles_command_line").is_true();

            for (int i = 0; i < argc; ++i)
            {

               auto filtered_arg = args[i];

               if (i > 0 && (bApplicationHandlesCommandLine || is_platform_option(filtered_arg)))
                  continue;

               filtered_args[filtered_argc++] = filtered_arg;
            }

            // Inspect registration before run() unregisters the application on exit.
            GError * pregistrationerror = nullptr;
            if (!g_application_register(G_APPLICATION(m_pgtkapplication), nullptr, &pregistrationerror))
            {

               string strError = pregistrationerror ? pregistrationerror->message : "unknown registration error";
               if (pregistrationerror) g_error_free(pregistrationerror);
               g_free(filtered_args);
               error() << "GTK3 application registration failed: " << strError;
               throw ::exception(error_failed, strError);

            }
            auto bRemote = g_application_get_is_remote(G_APPLICATION(m_pgtkapplication));
            information() << "GTK3 application registered: remote=" << bRemote;
            if (bRemote)
            {

               warning() << "GTK3 forwarded this launch to an existing D-Bus application instance: " << strId;

            }

            int status = g_application_run(G_APPLICATION(m_pgtkapplication), filtered_argc, filtered_args);
            information() << "GTK3 application loop returned: status=" << status;

            g_free(filtered_args);

            //g_application_run(G_APPLICATION(m_pgtkapplication), argc, args);

            //g_application_run(G_APPLICATION(m_pgtkapplication), __argc, __argv);

            // //g_application_run (G_APPLICATION(m_pgtkapplication), ::system()->get_argc(), ::system()->get_args());
            // //aaa_x11_main();
            //
            //
            // while(::task_get_run())
            // {
            //
            //    preempt(1_s);
            //
            // }

            // if(::system()->m_pmanualresethappeningMainLoopEnd)
            // {
            //
            //    ::system()->m_pmanualresethappeningMainLoopEnd->set_happening();
            //
            // }

         }


         ::string windowing::file_icon_path(const ::scoped_string & scopedstrPath, ::i32 iSize)
         {
            string strPath(scopedstrPath);
            auto pstrIconPath = std::make_shared < string >();
            user_send([strPath, iSize, pstrIconPath]()
            {
               auto pfile = g_file_new_for_path(strPath.c_str());
               if (!pfile) return;
               auto pinfo = g_file_query_info(pfile, G_FILE_ATTRIBUTE_STANDARD_ICON,
                  G_FILE_QUERY_INFO_NONE, nullptr, nullptr);
               GIcon * picon = pinfo ? g_file_info_get_icon(pinfo) : nullptr;
               GIcon * pfallback = nullptr;
               if (!picon)
               {
                  // Virtual files have no local inode. Guess the type from their name.
                  auto pszType = g_content_type_guess(strPath.c_str(), nullptr, 0, nullptr);
                  pfallback = pszType ? g_content_type_get_icon(pszType) : nullptr;
                  g_free(pszType);
                  picon = pfallback;
               }
               if (picon && G_IS_FILE_ICON(picon))
               {
                  auto pszPath = g_file_get_path(g_file_icon_get_file(G_FILE_ICON(picon)));
                  if (pszPath) *pstrIconPath = pszPath;
                  g_free(pszPath);
               }
               else if (picon)
               {
                  auto ptheme = gtk_icon_theme_get_default();
                  auto piconinfo = ptheme ? gtk_icon_theme_lookup_by_gicon(ptheme, picon,
                     iSize, GTK_ICON_LOOKUP_FORCE_SIZE) : nullptr;
                  if (piconinfo)
                  {
                     auto pszPath = gtk_icon_info_get_filename(piconinfo);
                     if (pszPath) *pstrIconPath = pszPath;
                     g_object_unref(piconinfo);
                  }
               }
               if (pfallback) g_object_unref(pfallback);
               if (pinfo) g_object_unref(pinfo);
               g_object_unref(pfile);
            });
            return *pstrIconPath;
         }

         void windowing::windowing_post_quit()
         {

            if (!m_pgtkapplication) return;
            auto application = G_APPLICATION(g_object_ref(m_pgtkapplication));
            // Dispatch directly through GLib: the system node may already be
            // released when the system task asks the native loop to stop.
            user_post([application]()
            {

               g_application_quit(application);
               g_object_unref(application);

            });

         }


         // void windowing::_on_activate_gtk_application()
         // {
         //
         //    // if (m_callbackOnActivateGtkApplication)
         //    // {
         //    //
         //    //    m_callbackOnActivateGtkApplication();
         //    //
         //    // }
         //    // else
         //    // {
         //    //
         //    //    //auto prequest = create_newø<::request>();
         //    //
         //    //    //application()->post_request(prequest);
         //    //
         //    //    //system()->defer_post_initial_request();
         //    //
         //    //    //system()->post_aaa_application_start();
         //    //    //system()->defer_post_aaa_application_start_file_open_request();
         //    //    //system()->post_aaa_application_started();
         //    //
         //    //    windowing_application_on_start();
         //    //
         //    // }
         //
         //    ::g::acme::windowing::windowing::_on_activate_gtk_application();
         //
         // }


         ::acme::windowing::display* windowing::acme_display()
         {

            //return ::platform::node::x11_get_display();

            //defer_initialize_windowing_system();

            if (!m_pacmedisplay)
            {

               constructø(m_pacmedisplay);


               // !!! I have removed this call from here:
               // at netbsd (and maybe other systems) open display here is called before
               // the main loop starts running. And Open Display in this platform need to
               // run at the main loop. So open display doesn't run. The call from open_display
               // to the main thread is synchronous, so it wait for something that is not
               // going to run.
               // m_pacmedisplay->open_display();


            }

            //      if(m_pvoidX11Display == NULL)
            //      {
            //
            //         m_pvoidX11Display = fetch_windowing_system_display();
            //
            //      }
            //
            //      return m_pvoidX11Display;

            return m_pacmedisplay;

         }


         ::gtk3::acme::windowing::window* windowing::_window(GtkWindow* pgtkwindow)
         {

            _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

            auto pgtk3acmewindowingwindow = m_windowmap[pgtkwindow];

            if (!pgtk3acmewindowingwindow)
            {

               return nullptr;

            }

            return pgtk3acmewindowingwindow;

         }


         void windowing::_set_window(GtkWindow* pgtkwindow, ::gtk3::acme::windowing::window* pgtk3acmewindowingwindow)
         {

            _synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

            m_windowmap[pgtkwindow] = pgtk3acmewindowingwindow;

         }


         void windowing::send(const ::procedure& procedure)
         {

            if (::is_main_thread())
            {

               information() << "windowing::_user_send main thread";

               procedure();

               return;

            }

            information() << "windowing::_user_send not user thread";

            //__matter_send_procedure(this, this, &node::node_post, procedure);

            //      CLASS_DECL_ACME bool main_synchronous(const class time & time, const ::procedure & function)
            //      {

            auto pevent = allocateø manual_reset_happening();

            user_post([ procedure, pevent ]
            {

               procedure();

               pevent->set_happening();

            });

            auto timeout = procedure.timeout();

            if (pevent->wait(timeout).failed())
            {

               if (::task_get_run())
               {
                  throw ::exception(error_timeout);
               }
               //pevent.release();

               //return false;

            }

            ///return true;
            //
            //      }


         }


         //~ void windowing::_user_post(const ::procedure & procedure)
         //~ {

         //~ node()->user_post(procedure);

         //~ }


         //~ void windowing::display_error_trap_push(int i)
         //~ {


         //~ //node()->windowing_system_display_error_trap_push(i);

         //~ //      if(::windowing::get_ewindowing() == ::windowing::e_windowing_x11)
         //~ //      {
         //~ //
         //~ //         GdkDisplay *gdkdisplay;
         //~ //
         //~ //         gdkdisplay = gdk_display_get_default ();
         //~ //         gdk_x11_display_error_trap_push (gdkdisplay);
         //~ //
         //~ //      }

         //~ }


         //~ void windowing::display_error_trap_pop_ignored(int i)
         //~ {

         //~ //node()->windowing_system_display_error_trap_pop_ignored(i);
         //~ //      if(::windowing::get_ewindowing() == ::windowing::e_windowing_x11)
         //~ //      {
         //~ //
         //~ //         GdkDisplay *gdkdisplay;
         //~ //         gdkdisplay = gdk_display_get_default ();
         //~ //         gdk_x11_display_error_trap_pop_ignored (gdkdisplay);
         //~ //
         //~ //      }

         //~ }


         //
         //    void node::sync(const ::procedure & procedure)
         //    {
         //
         //        system()->acme_windowing()->x11_sync(procedure);
         //
         //    }
         //
         //
         //    void node::async(const ::procedure & procedure)
         //    {
         //
         //        system()->acme_windowing()->x11_async(procedure);
         //
         //    }
         //
         //
         //    void node::display_error_trap_push(int i)
         //    {
         //
         //
         //    }
         //
         //
         //    void node::display_error_trap_pop_ignored(int i)
         //    {
         //
         //
         //    }


         ::pointer < ::pixmap > windowing::get_pixmap_from_file(const ::block & block)
         {


            auto psurface = cairo_surface_from_file_in_memory(block.data(), block.size());

            if (::is_null(psurface))
            {

               throw ::exception(error_failed);

            }

            auto ppixmap = pixmap_from_cairo_surface(psurface);

            cairo_surface_destroy(psurface);

            return ppixmap;

         }


         bool windowing::shell_open(const ::file::path& path)
         {

            print_line("gtk3::acme::windowing::windowing::shell_open: \"" + path + "\"");

            application()->fork([this,path]()
            {

               post([path]()
               {

                  gdk::open_file_with_default_app_async(path);

               });

            });

            return true;

         }


         void windowing::each_window(const ::function < void(::acme::windowing::window*) > & function)
         {

            for (auto & ppair: m_mapWindow)
            {

               auto pacmewindowingwindow = ppair.element2();

               try
               {

                  function(pacmewindowingwindow);

               }
               catch (...)
               {



               }

            }

         }

      } // namespace windowing


   } // namespace acme


} // namespace gtk3
