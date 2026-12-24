// created by Camilo <3CamiloSasukeThomasBorregaardSoerensen
// recreated by Camilo 2021-01-28 22:20 <3TBS, Mummi and bilbo!!
// hi5 contribution...
#pragma once


#include "windowing_posix/window.h"
#include "_wayland.h"
//#include "acme/operating_system/x11/_atom.h"
#include "acme/prototype/geometry2d/rectangle_array.h"
#include "acme_windowing_jammy_wayland/window.h"
#include "jammy_xkb_text_composition.h"



namespace windowing_jammy_wayland
{

   class window :
        virtual public ::acme_windowing_jammy_wayland::window,
    virtual public ::windowing_posix::window
   {
   public:

      jammy_xkb_text_composition m_text_composition;



      void create_window(::enum_parallelization eparallelization) override;
      void _create_window() override;
      void destroy() override;
      void set_window_text(const ::scoped_string & title) override;
      void main_send(const ::procedure & p) override { ::acme_windowing_jammy_wayland::window::main_send(p); }
      void main_post(const ::procedure & p) override { ::acme_windowing_jammy_wayland::window::main_post(p); }
      void user_send(const ::procedure & p) override { main_send(p); }
      void user_post(const ::procedure & p) override { main_post(p); }
      void show_window(::user_interface::enum_show_window state) override;
      void _window_show_change_visibility(::e_display state, const ::user::activation & activation) override;
      bool _configure_window_unlocked(const class ::zorder &, const ::user::activation &, bool noZorder, ::e_display state) override;
      bool _strict_set_window_position_unlocked(int x, int y, int cx, int cy, bool noMove, bool noSize) override;
      bool is_window() override { return ::acme_windowing_jammy_wayland::window::is_window(); }
      bool is_window_visible() override { return is_window() && m_visible; }
      bool _is_window_visible_unlocked() override { return is_window_visible(); }
      bool is_iconic() override { return false; }
      bool is_active_window() override { return m_focused; }
      bool has_keyboard_focus() override { return m_bKeyboardFocus; }
      void set_keyboard_focus(::acme::user::interaction * interaction) override;
      void set_keyboard_focus() override;
      void native_focus(bool active) override;
      void native_configure(int width, int height) override;
      void native_close() override;
      void native_motion(double x, double y) override;
      void native_button(uint32_t button, bool pressed, double x, double y) override;
      void native_scroll(double delta) override;
      void native_key(uint32_t code, uint32_t symbol, bool pressed, const ::string & text, bool allow_text) override;
      bool set_window_position(const class ::zorder &, int x, int y, int cx, int cy,
         const ::user::activation &, bool noZorder, bool noMove, bool noSize, ::e_display state) override;
      bool defer_perform_entire_reposition_process(::user::mouse *) override;
      bool defer_perform_entire_resizing_process(const ::experience::e_frame &, ::user::mouse *) override;
      void window_update_screen() override;
   private:
      void deliver_mouse(::user::enum_message message, double x, double y);
   };

} // namespace windowing_jammy_wayland



