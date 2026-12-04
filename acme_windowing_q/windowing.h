//
// Created by camilo on 2024-05-26 21:59 <3ThomasBorregaardSorensen!!
//
#pragma once


#include "acme/windowing/windowing.h"
#include "acme/parallelization/manual_reset_happening.h"
#include "micro_window.h"
#include <mutex>
#include <vector>
#ifdef number
#error "macro 'number' defined here"
#endif
#include <QApplication>


namespace q
{


   namespace acme
   {


      namespace windowing
      {


         class CLASS_DECL_COMMON_Q windowing :
                 virtual public ::acme::windowing::windowing//,
               //virtual public ::kde6::micro::window
         {
         public:


            QApplication * m_pqapplication;

            std::mutex m_mutexWindowingReady;
            manual_reset_happening m_happeningWindowingReady;
            std::vector<::procedure> m_procedureaAfterWindowingReady;
            bool m_bWindowingReady;

            ::map < QWidget *, ::pointer < ::acme::windowing::window > > m_mapWindow;


            windowing();
            ~windowing() override;

            //::e_status defer_initialize_windowing_system() override;
            void initialize_windowing() override;
            ::acme::windowing::display * acme_display() override;


            void each_window(const ::function < void(::acme::windowing::window*) > & function) override;



            bool defer_release_mouse_capture(::thread * pthread, ::acme::windowing::window * pwindow) override;

            ::windowing::enum_windowing calculate_ewindowing() override;

            void user_send(const ::procedure & procedure) override;
            void user_post(const ::procedure & procedure) override;
            void post_after_windowing_ready(const ::procedure & procedure) override;
            void display_error_trap_push(int i) override;
            void display_error_trap_pop_ignored(int i) override;


            void main_post(const ::procedure & procedureParam) override;


            //virtual void _on_activate_kde_application();


            void windowing_application_on_system_start() override;

/// call main or run?!?!?!
            //void windowing_application_main_loop() override;
            void run() override;
            void windowing_post_quit() override;


            ::pixmap_pointer get_pixmap_from_file(const ::block & block) override;


      //   ::e_status x11_initialize() override;
      //   void * x11_get_display() override;
      //   void x11_sync(const ::procedure & procedure) override;
      //   void x11_async(const ::procedure & procedure) override;
      //   void x11_display_error_trap_push(int i) override;
      //   void x11_display_error_trap_pop_ignored(int i) override;

            bool dark_mode() override;


            ::acme::windowing::window* acme_windowing_window(const ::operating_system::window & window) override;


         };


      } // namespace windowing


   } //namespace acme


} // namespace q




