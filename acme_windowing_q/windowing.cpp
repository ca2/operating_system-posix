//
// Created by camilo on 2024-05-26 22:03 <3ThomasBorregaardSorensen!!
//
#include "platform.h"
#include "windowing.h"
#include "acme/constant/windowing2.h"
#include "acme/integrate/qt/image.h"
#include "acme/nano/nano.h"
#include "acme/windowing/display.h"
#include "acme/user/micro/user.h"
#include "acme/parallelization/manual_reset_happening.h"
#include "acme/platform/application.h"
#include "acme/platform/node.h"
#include "acme/platform/system.h"
#include <QImage>
#include <QByteArray>
#include <QThread>
#include <exception>

#include "acme/windowing/window.h"
//#include <X11/Xatom.h>
//#include <xkbcommon/xkbcommon.h>
//#include <X11/XKBlib.h>
//#include <X11/Xutil.h>
#include <QTimer>

#define DEEP_LOG_HERE 0


#if defined(__FreeBSD__)
void load_freebsd_kde_session_environment();
#endif

namespace q
{


   namespace acme
   {


      namespace windowing
      {


         windowing::windowing()
         {

            m_pqapplication = nullptr;
            m_bWindowingReady = false;

         }


         windowing::~windowing()
         {

            //if(m_pqapplication)


         }


//   ::e_status windowing::defer_initialize_windowing()
//   {
//
////      if (m_estatusInitializeX11 == error_not_initialized)
////      {
////
////         m_estatusInitializeX11 = initialize_windowing();
////
////      }
////
////      return m_estatusInitializeX11;
//
//         return ::success;
//
//   }


         void windowing::initialize_windowing()
         {

            informationf("node_gtk3::node::x11_initialize");

//      informationf("node_gtk3::node::x11_initialize going to call x11_init_threads");
//
//      if (!system()->acme_windowing()->init_threads())
//      {
//
//         return ::error_failed;
//
//      }

            // gdk_x11 does error handling?!?!?!
            //XSetErrorHandler(_c_XErrorHandler);

            //g_pmutexX11 = ___new ::pointer < ::parallelization::mutex >();

//      return ::success;

         }


         ::acme::windowing::display * windowing::acme_display()
         {

            if(!m_pacmedisplay)
            {


               constructø(m_pacmedisplay);


            }

//      //return ::platform::node::x11_get_display();
//
//      defer_initialize_windowing();
//
////      if(m_pvoidX11Display == NULL)
////      {
////
////         m_pvoidX11Display = fetch_windowing_display();
////
////      }
////
////      return m_pvoidX11Display;

            return m_pacmedisplay;

         }


         void windowing::each_window(const ::function < void(::acme::windowing::window*) > & function)
         {

            for (auto & pacmewindowingwindow : m_mapWindow.payloads())
            {

               if (pacmewindowingwindow)
               {

                  function(pacmewindowingwindow);

               }

            }

         }


         bool windowing::defer_release_mouse_capture(::thread * pthread, ::acme::windowing::window * pwindow)
         {

            if(m_pacmewindowingwindowMouseCapture.m_p != pwindow)
            {

               return false;

            }

            if (m_pacmewindowingwindowMouseCapture)
            {

               m_pacmewindowingwindowMouseCapture->release_mouse_capture();

            }

            m_pacmewindowingwindowMouseCapture.release();

            return true;

         }


         ::windowing::enum_windowing windowing::calculate_ewindowing()
         {

            QString platformName = QGuiApplication::platformName();

            if (platformName == "wayland") {
               //qDebug() << "The system is running under Wayland.";
               return ::windowing::e_windowing_wayland;
            } else if (platformName == "xcb") {
               //qDebug() << "The system is running under X11.";
               return ::windowing::e_windowing_xcb;
            } else {
               //qDebug() << "Unknown platform:" << platformName;
               return ::windowing::e_windowing_unknown;
            }

         }


         void windowing::user_send(const ::procedure & procedure)
         {

            QApplication * papplication;

            bool bWindowingReady;

            {

               std::lock_guard<std::mutex> lock(m_mutexWindowingReady);

               papplication = m_pqapplication;

               bWindowingReady = m_bWindowingReady;

            }

            if (papplication && QThread::currentThread() == papplication->thread())
            {

               procedure();

               return;

            }

            if (!papplication && ::is_main_thread())
            {

               information() << "[qt.dispatch] synchronous call rejected on main thread because QApplication does not exist; windowing="
                  << static_cast<const void *>(this);

               throw ::exception(error_not_ready, "Qt windowing application does not exist");

            }

            if (!bWindowingReady || !papplication)
            {

               information() << "[qt.dispatch] synchronous call waiting for the Qt event loop; windowing="
                  << static_cast<const void *>(this)
                  << " application=" << static_cast<const void *>(papplication);

               if (!m_happeningWindowingReady.wait(procedure.timeout()))
               {

                  information() << "[qt.dispatch] timed out waiting for the Qt event loop to become ready; windowing="
                     << static_cast<const void *>(this);

                  throw ::exception(error_timeout, "Timed out waiting for the Qt windowing event loop to become ready");

               }

               {

                  std::lock_guard<std::mutex> lock(m_mutexWindowingReady);

                  papplication = m_pqapplication;

               }

               if (!papplication)
               {

                  information() << "[qt.dispatch] synchronous call rejected because QApplication does not exist after wait; windowing="
                     << static_cast<const void *>(this);

                  throw ::exception(error_not_ready, "Qt windowing application does not exist");

               }

            }

            if (::is_main_thread()) {

               procedure();

               return;

            }

            //__matter_send_procedure(this, this, &node::node_post, procedure);

//      CLASS_DECL_ACME bool main_synchronous(const class time & time, const ::procedure & function)
//      {

            auto pevent = allocateø manual_reset_happening();

#if DEEP_LOG_HERE >= 9
            information() << "[qt.dispatch] synchronous call queued from thread "
               << QThread::currentThreadId() << " timeout=" << procedure.timeout();
#endif

            user_post([this, procedure, pevent]
                      {

#if DEEP_LOG_HERE >= 9
                         information() << "[qt.dispatch] synchronous callback started on thread "
                            << QThread::currentThreadId();
#endif

                         procedure();

                         pevent->set_happening();

#if DEEP_LOG_HERE >= 9
                         information() << "[qt.dispatch] synchronous callback completed";
#endif

                      });

            if (!pevent->wait(procedure.timeout())) {

               information() << "[qt.dispatch] synchronous call timed out waiting for the Qt callback";

               throw ::exception(error_timeout);
               //pevent.release();

               //return false;

            }

            ///return true;
//
//      }


         }


   void windowing::main_post(const ::procedure & procedure)
   {

      user_post(procedure);

   }


         void windowing::display_error_trap_push(int i)
         {


            //node()->windowing_display_error_trap_push(i);

//      if(::windowing::get_ewindowing() == ::windowing::e_windowing_x11)
//      {
//
//         GdkDisplay *gdkdisplay;
//
//         gdkdisplay = gdk_display_get_default ();
//         gdk_x11_display_error_trap_push (gdkdisplay);
//
//      }

         }


         void windowing::display_error_trap_pop_ignored(int i)
         {

            //node()->windowing_display_error_trap_pop_ignored(i);
//      if(::windowing::get_ewindowing() == ::windowing::e_windowing_x11)
//      {
//
//         GdkDisplay *gdkdisplay;
//         gdkdisplay = gdk_display_get_default ();
//         gdk_x11_display_error_trap_pop_ignored (gdkdisplay);
//
//      }

         }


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


         // void windowing::_on_activate_kde_application()
         // {
         //
         //
         //    information() << "q::acme::windowing::windowing::_on_activate_kde_application";
         //
         //    //g_object_ref(m_pgtkapplication);
         //
         //    // auto pdisplay = createø<::windowing::display>();
         //    //
         //    //
         //    //
         //    // pdisplay->initialize_display(this);
         //    //
         //
         //    auto pdisplay = this->acme_display();
         //
         //    if (!pdisplay) {
         //
         //       throw ::exception(error_no_interface,
         //                         "Failed to cast pdisplay to m_pdisplay at windowing_kde5::windowing::initialize");
         //
         //    }
         //
         //
         //    // This seems not to work with "foreign" windows
         //    // (X11 windows not created with Gdk)
         //    //x11_add_filter();
         //
         //    //information() << "node_kde5::_on_activate_gtk_application on user_post";
         //
         //
         //    // auto pgtksettingsDefault = gtk_settings_get_default();
         //    //
         //    // if (pgtksettingsDefault)
         //    // {
         //    //
         //    //    m_pGtkSettingsDefault = G_OBJECT(pgtksettingsDefault);
         //    //
         //    //    g_object_ref (m_pGtkSettingsDefault);
         //    //
         //    //    {
         //    //
         //    //       gchar *theme_name = nullptr;
         //    //
         //    //       g_object_get(m_pGtkSettingsDefault, "gtk-theme-name", &theme_name, NULL);
         //    //
         //    //       m_strOsUserTheme = theme_name;
         //    //
         //    //       g_free(theme_name);
         //    //
         //    //    }
         //    //
         //    //    {
         //    //
         //    //       gchar *icon_theme_name = nullptr;
         //    //
         //    //       g_object_get(m_pGtkSettingsDefault, "gtk-icon-theme-name", &icon_theme_name, NULL);
         //    //
         //    //       m_strOsUserIconTheme = icon_theme_name;
         //    //
         //    //       g_free(icon_theme_name);
         //    //
         //    //    }
         //    //
         //    //
         //    //    auto preturnTheme = g_signal_connect_data(
         //    //            m_pGtkSettingsDefault,
         //    //            "notify::gtk-theme-name",
         //    //            //"gtk-private-changed",
         //    //            G_CALLBACK(gtk_settings_gtk_theme_name_callback),
         //    //            this,
         //    //            NULL,
         //    //            G_CONNECT_AFTER);
         //    //
         //    //    auto preturnIconTheme = g_signal_connect_data(
         //    //            m_pGtkSettingsDefault,
         //    //            "notify::gtk-icon-theme-name",
         //    //            //"gtk-private-changed",
         //    //            G_CALLBACK(gtk_settings_gtk_icon_theme_name_callback),
         //    //            this,
         //    //            NULL,
         //    //            G_CONNECT_AFTER);
         //    //
         //    //    //g_object_ref(preturn);
         //    //
         //    //    //printf("return %" PRIiPTR, preturn);
         //    //
         //    //    //printf("return %" PRIiPTR, preturn);
         //    //
         //    // }
         //
         //    //gtk_add_idle_source(this);
         //
         //    // auto psystem = system();
         //    //
         //    // psystem->defer_post_initial_request();
         //
         //    //system()->post_aaa_application_start();
         //    //system()->defer_post_aaa_application_start_file_open_request();
         //    //system()->post_aaa_application_started();
         //
         //    //windowing_application_on_start();
         //
         //    on_activate();
         //
         // }


         void windowing::windowing_application_on_system_start()
         {

            system()->on_branch_system_from_main_thread_startup(this);

         }


         //void windowing::windowing_application_main_loop()
         void windowing::run()
         {

            ::string strId = application()->m_strAppId;

            strId.find_replace("/", ".");
            strId.find_replace("-", "_");

            //gtk_init();

#if defined(__FreeBSD__)
            load_freebsd_kde_session_environment();
#endif

            int argc = ::system()->get_argc();

            auto pqapplication = new QApplication(argc, ::system()->get_args());

            {

               std::lock_guard<std::mutex> lock(m_mutexWindowingReady);

               m_pqapplication = pqapplication;

            }

            information() << "[qt.dispatch] QApplication created; windowing="
               << static_cast<const void *>(this)
               << " application=" << static_cast<const void *>(m_pqapplication);

            auto handleApplicationState = [this](Qt::ApplicationState state) ->void
            {
               if (state == Qt::ApplicationActive) {
                  // Application is now in the foreground/active
                  //m_papplication->post_request(nullptr);
               }
            };


            // Connect the application state change signal to your handler
            //QObject::connect(m_pqapplication, &QGuiApplication::applicationStateChanged,
              //               handleApplicationState);

            // void MyClass::handleApplicationState(Qt::ApplicationState state) {
            //    if (state == Qt::ApplicationActive) {
            //       // Application is now in the foreground/active
            //    }
            // }

            m_pqapplication->setQuitOnLastWindowClosed(false);

            // This executes immediately after the event loop starts
            QTimer::singleShot(0, m_pqapplication, [this]()
            {

               std::vector<::procedure> procedurea;

               {

                  std::lock_guard<std::mutex> lock(m_mutexWindowingReady);

                  m_bWindowingReady = true;

                  procedurea.swap(m_procedureaAfterWindowingReady);

               }

               m_happeningWindowingReady.set_happening();

               information() << "[qt.dispatch] Qt event loop ready; windowing="
                  << static_cast<const void *>(this)
                  << " application=" << static_cast<const void *>(m_pqapplication)
                  << " deferredCallbacks=" << procedurea.size();

               for (const auto & procedure : procedurea)
               {

                  user_post(procedure);

               }

            });
            //on_application_activate();

            //_on_activate_kde_application();

            //m_pgtkapplication = gtk_application_new (strId, G_APPLICATION_DEFAULT_FLAGS);

            //g_signal_connect (m_pgtkapplication, "activate", G_CALLBACK(on_activate_gtk_application), this);


            // Retrieve system settings and listen for changes in dark mode preference
            //GtkSettings *settings = gtk_settings_get_default();
            //update_theme_based_on_system(settings, NULL); // Check initial state
            //g_signal_connect(settings, "notify::gtk-application-prefer-dark-theme", G_CALLBACK(update_theme_based_on_system), NULL);

            // Get the current GTK theme name (or any other available property)
            //gboolean b=1;
            //g_object_set(settings, "gtk-application-prefer-dark-theme", TRUE, NULL);
            //g_print("Current theme: %s\n", theme_name);

            // Free the allocated string after use
            //g_free(theme_name);

            ///GtkSettings *settings = gtk_settings_get_default();
            //g_object_set(settings, "gtk-enable-animations", FALSE, NULL);

            //g_application_hold(G_APPLICATION(m_pgtkapplication));


            // if(m_pdisplay->is_wayland())
            // {
            //
            //
            //
            // }

            m_pqapplication->exec();


            //g_application_run (G_APPLICATION(m_pgtkapplication), ::system()->get_argc(), ::system()->get_args());
            //aaa_x11_main();

            //
            // while(::task_get_run())
            // {
            //
            //    preempt(1_s);
            //
            // }

         }


         void windowing::windowing_post_quit()
         {

            auto quitApplication = [this]()
            {

               m_pqapplication->quit();

            };

            main_post(quitApplication);

         }


         void windowing::user_post(const ::procedure & procedure)
         {

            QApplication * papplication;

            bool bDeferred = false;

            {

               std::lock_guard<std::mutex> lock(m_mutexWindowingReady);

               papplication = m_pqapplication;

               if (!m_bWindowingReady || !m_pqapplication)
               {

                  m_procedureaAfterWindowingReady.push_back(procedure);

                  bDeferred = true;

               }

            }

            if (bDeferred)
            {

               information() << "[qt.dispatch] queued call deferred until the Qt event loop is ready; windowing="
                  << static_cast<const void *>(this)
                  << " application=" << static_cast<const void *>(papplication);

               return;

            }

            // invoke on the main thread
            auto bAccepted = QMetaObject::invokeMethod(
               papplication,
               [this, procedure]
               {

#if DEEP_LOG_HERE >= 9
                  information() << "[qt.dispatch] queued callback started on thread "
                     << QThread::currentThreadId();
#endif

                  try
                  {

                     procedure();

#if DEEP_LOG_HERE >= 9
                     information() << "[qt.dispatch] queued callback completed";
#endif

                  }
                  catch (const ::exception & exception)
                  {

                     information() << "[qt.dispatch] queued callback threw ::exception: "
                        << exception.get_message() << " details=" << exception.m_strDetails;

                  }
                  catch (const std::exception & exception)
                  {

                     information() << "[qt.dispatch] queued callback threw std::exception: "
                        << exception.what();

                  }
                  catch (...)
                  {

                     information() << "[qt.dispatch] queued callback threw an unknown exception";

                  }

               },
               Qt::QueuedConnection);

#if DEEP_LOG_HERE >= 9
            information() << "[qt.dispatch] Qt queued callback accepted=" << bAccepted
               << " application=" << static_cast<const void *>(papplication)
               << " windowing=" << static_cast<const void *>(this)
               << " callerThread=" << QThread::currentThreadId();
#else
            if (!bAccepted)
            {

               warning() << "[qt.dispatch] Qt queued callback accepted=0"
                  << " application=" << static_cast<const void *>(papplication)
                  << " windowing=" << static_cast<const void *>(this)
                  << " callerThread=" << QThread::currentThreadId();

            }
#endif


         }


         void windowing::post_after_windowing_ready(const ::procedure & procedure)
         {

            user_post(procedure);

         }


         ::pixmap_pointer windowing::get_pixmap_from_file(const ::block & block)
         {

            QByteArray imageData = QByteArray::fromRawData((const_char_pointer )block.data(), block.size());  // Replace with actual image bytes and size

            // Create a QImage object
            QImage qimage;

            // Load the image from the QByteArray
            if (!qimage.loadFromData(imageData))
            {

               return {};

            }

            auto qimage32 = qimage.convertToFormat(QImage::Format_ARGB32_Premultiplied);

            auto ppixmap = create_newø<::pixmap >();

            ::i32_size size(qimage32.width(), qimage32.height());

            auto pimage32 = (::image32_t *) qimage32.data_ptr();

            auto iScan = qimage32.bytesPerLine();

            ppixmap->create_from_data(size, pimage32, iScan, true, ::e_flag_success);

            return ppixmap;

         }


         bool windowing::dark_mode()
         {

            //_fetch_user_color();

//            auto pthemecolors = _get_os_theme_colors();
//
//            auto bDarkMode = pthemecolors->m_colorBack.get_luminance() < 0.5;
//
//            return bDarkMode;

            return false;

         }


         ::acme::windowing::window* windowing::acme_windowing_window(const ::operating_system::window & window)
         {

            auto pacmewindowingwindow = window._get_acme_windowing_window();

            if (::is_null(pacmewindowingwindow))
            {

               return nullptr;

            }

            return pacmewindowingwindow;

         }


      } // namespace windowing


   } //namespace acme


} // namespace q



