// created by Camilo <3CamiloSasukeThomasBorregaardSoerensen
// recreated by Camilo 2021-01-28 22:20 <3TBS, Mummi and bilbo!!
// hi5 contribution...
#include "platform.h"
#include "window.h"
#include "acme_windowing_jammy_wayland/window_base.h"
#include "jammy_xkb_text_composition.h"
#include "acme/user/user/key.h"
#include "aura/platform/session.h"
#include "aura/user/user/interaction.h"
#include "aura/user/user/plain_edit.h"
#include "aura/user/user/interaction_thread.h"
#include "aura/user/user/interaction_graphics_thread.h"
#include "aura/message/user.h"
#include "aura/windowing/cursor.h"

#include <cstdlib>
#include <linux/input-event-codes.h>
#include <xkbcommon/xkbcommon-keysyms.h>

namespace windowing_jammy_wayland
{

   void window::create_window(::enum_parallelization eparallelization)
   {
      ::windowing::window::create_window(eparallelization);
   }
   void window::_create_window()
   {
      ::acme_windowing_jammy_wayland::window::_create_window();
   }
   void window::on_after_native_create_window()
   {
      ::cast<::user::interaction> interaction = m_pacmeuserinteraction;
      if (interaction)
      {
         auto lresult = interaction->send_message(::user::e_message_create, 0, 0);
         if (lresult == -1)
         {
            throw ::exception(error_failed);
         }
         native_configure(m_sizeWindow.cx, m_sizeWindow.cy);
      }
   }
   void window::destroy_window()
   {
      if (user_interaction())
         ::windowing_posix::window::destroy_window();
      else
         ::acme_windowing_jammy_wayland::window::destroy_window();
   }
   void window::destroy()
   {
      if (!user_interaction())
      {
         ::acme_windowing_jammy_wayland::window::destroy_window();
      }
      else
      {
         m_visible = false;
         if (m_pacmewindowingjammywaylandwindow) m_pacmewindowingjammywaylandwindow->detach_events();
      }
      m_pnanographicscontext.defer_destroy_and_release();
      ::windowing_posix::window::destroy();
   }
   void window::set_mouse_capture()
   {
      if (user_interaction())
         ::windowing_posix::window::set_mouse_capture();
      else
         ::acme_windowing_jammy_wayland::window::set_mouse_capture();
   }
   bool window::has_mouse_capture()
   {
      return user_interaction()
         ? ::windowing_posix::window::has_mouse_capture()
         : ::acme_windowing_jammy_wayland::window::has_mouse_capture();
   }
   bool window::is_mouse_captured()
   {
      return user_interaction()
         ? ::windowing_posix::window::is_mouse_captured()
         : ::acme_windowing_jammy_wayland::window::is_mouse_captured();
   }
   void window::release_mouse_capture()
   {
      if (user_interaction())
         ::windowing_posix::window::release_mouse_capture();
      else
         ::acme_windowing_jammy_wayland::window::release_mouse_capture();
   }
   void window::native_configure(int width, int height)
   {
      if (width <= 0 || height <= 0) return;
      if (!user_interaction())
      {
         ::acme_windowing_jammy_wayland::window::native_configure(width, height);
         return;
      }
      ::pointer<window> hold(this);
      auto apply = [hold, width, height] {
         if (!hold->m_visible) return;
         // The initial configure must reach layout even if the compositor kept
         // our requested size; otherwise child views can stay at zero size.
         hold->m_sizeWindow = {width, height};
         hold->on_window_configuration_change();
         if (auto interaction = hold->user_interaction())
         {
            interaction->set_need_layout(); interaction->set_need_redraw(); interaction->post_redraw();
         }
      };
      if (m_puserthread) m_puserthread->post(apply); else apply();
   }
   void window::set_window_text(const ::scoped_string & title)
   {
      const ::string text(title);
      if (m_pacmewindowingjammywaylandwindow) m_pacmewindowingjammywaylandwindow->set_title(text.c_str());
   }
   void window::show_window(::user_interface::enum_show_window state)
   {
      const bool wasVisible = m_visible;
      ::acme_windowing_jammy_wayland::window::show_window(state);
      if (m_visible != wasVisible)
         if (auto interaction = user_interaction())
            interaction->post_message(::user::e_message_show_window, m_visible ? 1 : 0, 0);
   }
   void window::_window_show_change_visibility(::e_display state, const ::user::activation &)
   {
      if (m_pacmewindowingjammywaylandwindow)
         m_pacmewindowingjammywaylandwindow->set_state(state == e_display_zoomed, state == e_display_full_screen, state == e_display_iconic);
      show_window(state == e_display_none || state == e_display_hide
         ? ::user_interface::e_show_window_hide : ::user_interface::e_show_window_show_normal);
   }
   bool window::_configure_window_unlocked(const class ::zorder &, const ::user::activation & activation, bool, ::e_display state)
   {
      if (!m_pacmewindowingjammywaylandwindow) return false;
      _window_show_change_visibility(state, activation);
      return true;
   }
   bool window::_strict_set_window_position_unlocked(int, int, int cx, int cy, bool, bool noSize)
   {
      if (!m_pacmewindowingjammywaylandwindow) return false;
      if (!noSize && cx > 0 && cy > 0 && m_sizeWindow != ::i32_size(cx, cy))
      {
         m_sizeWindow = {cx, cy};
         m_pacmewindowingjammywaylandwindow->resize(cx, cy);
      }
      return true;
   }
   void window::native_close()
   {
      if (auto interaction = user_interaction()) interaction->post_message(::user::e_message_close);
      else ::acme_windowing_jammy_wayland::window::native_close();
   }
   void window::set_keyboard_focus(::acme::user::interaction * interaction)
   {
      if (m_pacmeuserinteractionKeyboardFocus == interaction) return;
      m_text_composition.reset();
      ::cast<::user::interaction> previous = m_pacmeuserinteractionKeyboardFocus;
      ::acme::windowing::window::set_keyboard_focus(interaction);
      if (previous) previous->on_kill_keyboard_focus();
      ::cast<::user::interaction> focused = m_pacmeuserinteractionKeyboardFocus;
      if (focused) focused->on_set_keyboard_focus();
   }
   void window::set_keyboard_focus()
   {
      // The compositor grants surface focus. Child focus is maintained by
      // acme::windowing::window::set_keyboard_focus(interaction).
      // Requesting a child must not try to activate a Wayland surface.
   }
   void window::native_focus(bool active)
   {
      if (!user_interaction())
      {
         ::acme_windowing_jammy_wayland::window::native_focus(active);
         return;
      }
      ::pointer<window> hold(this);
      auto deliver = [hold, active] {
         if (hold->m_focused == active) return;
         hold->m_focused = active;
         if (!active) hold->m_text_composition.reset();
         if (active)
         {
            hold->window_on_activate();
            hold->window_on_set_keyboard_focus();
         }
         else
         {
            hold->window_on_kill_keyboard_focus();
            hold->window_on_deactivate();
         }
         ::cast<::user::interaction> focused = hold->m_pacmeuserinteractionKeyboardFocus;
         if (focused)
         {
            if (!active)
               focused->on_kill_keyboard_focus();
            // Surface focus can return after a compositor shortcut while the
            // same control still owns ca2 keyboard focus.
            else if (::cast<::user::plain_edit> edit = focused)
               edit->on_restore_keyboard_focus();
            else
               focused->on_set_keyboard_focus();
         }
      };
      if (m_puserthread) m_puserthread->post(deliver); else deliver();
   }
   void window::deliver_mouse(::user::enum_message message, double x, double y)
   {
      auto mouse = create_newø<::message::mouse>();
      mouse->m_eusermessage = message; mouse->m_pwindow = this; mouse->m_operatingsystemwindow = operating_system_window();
      mouse->m_pointHost = {int(x), int(y)};
      // Surface-local coordinates; global coordinates are not exposed by Wayland.
      mouse->m_pointAbsolute = mouse->m_pointHost;
      ::pointer<window> hold(this);
      auto deliver = [hold, mouse] {
         if (hold->m_visible) hold->message_handler(mouse);
      };
      if (m_puserthread) m_puserthread->post(deliver); else deliver();
   }
   void window::native_motion(double x, double y)
   {
      if (!user_interaction())
      {
         ::acme_windowing_jammy_wayland::window::native_motion(x, y);
         return;
      }
      deliver_mouse(::user::e_message_mouse_move, x, y);
   }
   void window::native_button(uint32_t button, bool pressed, double x, double y)
   {
      if (!user_interaction())
      {
         ::acme_windowing_jammy_wayland::window::native_button(button, pressed, x, y);
         return;
      }
      auto message = pressed ? ::user::e_message_left_button_down : ::user::e_message_left_button_up;
      if (button == BTN_RIGHT) message = pressed ? ::user::e_message_right_button_down : ::user::e_message_right_button_up;
      else if (button == BTN_MIDDLE) message = pressed ? ::user::e_message_middle_button_down : ::user::e_message_middle_button_up;
      else if (button != BTN_LEFT) return;
      if (pressed)
      {
         ::pointer<window> hold(this);
         auto dismiss = [hold] {
            if (auto interaction = hold->user_interaction())
            {
               auto menua = interaction->m_menua;
               for (auto & pmenu : menua)
               {
                  if (pmenu) pmenu->post_message(::user::e_message_close);
               }
            }
         };
         if (m_puserthread) m_puserthread->post(dismiss); else dismiss();
      }
      deliver_mouse(message, x, y);
   }
   void window::native_scroll(double delta, double x, double y)
   {
      auto mouse = create_newø<::message::mouse_wheel>();
      mouse->m_eusermessage = ::user::e_message_mouse_wheel;
      mouse->m_pwindow = this; mouse->m_operatingsystemwindow = operating_system_window();
      mouse->m_pointHost = {int(x), int(y)};
      mouse->m_pointAbsolute = mouse->m_pointHost;
      mouse->m_Δ = (short)(-delta * 12.0);
      ::pointer<window> hold(this);
      auto deliver = [hold, mouse] {
         if (hold->m_visible) hold->message_handler(mouse);
      };
      if (m_puserthread) m_puserthread->post(deliver); else deliver();
   }
   void window::native_key(uint32_t code, uint32_t symbol, bool pressed, const ::string & text, bool allow_text)
   {
      if (!user_interaction())
      {
         ::acme_windowing_jammy_wayland::window::native_key(code, symbol, pressed, text, allow_text);
         return;
      }
      auto key = create_newø<::message::key>();
      key->m_eusermessage = pressed ? ::user::e_message_key_down : ::user::e_message_key_up;
      key->m_pwindow = this; key->m_operatingsystemwindow = operating_system_window();
      key->m_wparam = symbol;
      key->m_lparam = 0;
      key->m_iCode = code;
      key->m_iVirtualKey = symbol;
      key->m_nRepCnt = 1;
      key->m_nFlags = 0;
      key->m_bExt = symbol == XKB_KEY_Left || symbol == XKB_KEY_Right || symbol == XKB_KEY_Up || symbol == XKB_KEY_Down;
      key->m_nChar = symbol;
      key->m_nScanCode = code + 8;
      key->m_ekey = ::user::e_key_none;
      if (symbol >= XKB_KEY_a && symbol <= XKB_KEY_z) key->m_ekey = (::user::enum_key)((int)::user::e_key_a + (int)(symbol - XKB_KEY_a));
      else if (symbol >= XKB_KEY_A && symbol <= XKB_KEY_Z) key->m_ekey = (::user::enum_key)((int)::user::e_key_a + (int)(symbol - XKB_KEY_A));
      else if (symbol >= XKB_KEY_0 && symbol <= XKB_KEY_9) key->m_ekey = (::user::enum_key)((int)::user::e_key_0 + (int)(symbol - XKB_KEY_0));
      else if (symbol == XKB_KEY_Escape) key->m_ekey = ::user::e_key_escape;
      else if (symbol == XKB_KEY_Return || symbol == XKB_KEY_KP_Enter) key->m_ekey = ::user::e_key_return;
      else if (symbol == XKB_KEY_space) key->m_ekey = ::user::e_key_space;
      else if (symbol == XKB_KEY_BackSpace || (symbol == XKB_KEY_NoSymbol && code == KEY_BACKSPACE)) key->m_ekey = ::user::e_key_back;
      else if (symbol == XKB_KEY_Delete || symbol == XKB_KEY_KP_Delete) key->m_ekey = ::user::e_key_delete;
      else if (symbol == XKB_KEY_Home || symbol == XKB_KEY_KP_Home
         || (symbol == XKB_KEY_NoSymbol && code == KEY_HOME)) key->m_ekey = ::user::e_key_home;
      else if (symbol == XKB_KEY_End || symbol == XKB_KEY_KP_End
         || (symbol == XKB_KEY_NoSymbol && code == KEY_END)) key->m_ekey = ::user::e_key_end;
      else if (symbol == XKB_KEY_Tab) key->m_ekey = ::user::e_key_tab;
      else if (symbol == XKB_KEY_Left) key->m_ekey = ::user::e_key_left;
      else if (symbol == XKB_KEY_Right) key->m_ekey = ::user::e_key_right;
      else if (symbol == XKB_KEY_Up) key->m_ekey = ::user::e_key_up;
      else if (symbol == XKB_KEY_Down) key->m_ekey = ::user::e_key_down;
      else if (symbol == XKB_KEY_Shift_L) key->m_ekey = ::user::e_key_left_shift;
      else if (symbol == XKB_KEY_Shift_R) key->m_ekey = ::user::e_key_right_shift;
      else if (symbol == XKB_KEY_Control_L) key->m_ekey = ::user::e_key_left_control;
      else if (symbol == XKB_KEY_Control_R) key->m_ekey = ::user::e_key_right_control;
      else if (symbol == XKB_KEY_Alt_L) key->m_ekey = ::user::e_key_left_alt;
      else if (symbol == XKB_KEY_Alt_R) key->m_ekey = ::user::e_key_right_alt;
      key->m_strText = text.c_str();
      ::pointer<window> hold(this);
      auto deliver = [this, hold, key, pressed, symbol, allow_text] {
         if (pressed && !hold->m_visible) return;
         if (auto session = hold->session(); session && key->m_ekey != ::user::e_key_none)
            session->set_key_pressed(key->m_ekey, pressed);

         const bool backspace = key->m_ekey == ::user::e_key_back;
         if (pressed && backspace && hold->m_text_composition.cancel_pending())
            return;
         hold->message_handler(key);
         if (backspace || !allow_text) return;

         std::string committed_text;
         if (!hold->m_text_composition.process(symbol, key->m_strText.c_str(), committed_text))
            return;

         auto character = create_newø<::message::key>();
         character->m_eusermessage = ::user::e_message_char;
         character->m_pwindow = hold;
         character->m_operatingsystemwindow = hold->operating_system_window();
         character->m_ekey = ::user::e_key_refer_to_text_member;
         character->m_strText = committed_text.c_str();
         hold->message_handler(character);
      };
      if (m_puserthread) m_puserthread->post(deliver); else deliver();
   }

   bool window::set_window_position(const class ::zorder &, int, int, int cx, int cy,
      const ::user::activation &, bool, bool, bool noSize, ::e_display state)
   {
      if (!m_pacmewindowingjammywaylandwindow) return false;
      const bool wasVisible = m_visible;
      if (!noSize && cx > 0 && cy > 0) { m_sizeWindow = {cx, cy}; m_pacmewindowingjammywaylandwindow->resize(cx, cy); }
      m_pacmewindowingjammywaylandwindow->set_state(state == e_display_zoomed, state == e_display_full_screen, state == e_display_iconic);
      m_visible = state != e_display_none && state != e_display_hide;
      if (!m_visible) m_pacmewindowingjammywaylandwindow->hide();
      else m_pacmewindowingjammywaylandwindow->show();
      if (m_visible != wasVisible)
         if (auto interaction = user_interaction())
            interaction->post_message(::user::e_message_show_window, m_visible ? 1 : 0, 0);
      return true;
   }
   void window::set_mouse_cursor(::windowing::cursor * pcursor)
   {
      ::windowing::window::set_mouse_cursor(pcursor);
      if (m_pacmewindowingjammywaylandwindow)
      {
         m_pacmewindowingjammywaylandwindow->set_cursor(pcursor ? pcursor->m_ecursor : e_cursor_default);
      }
   }

   bool window::defer_perform_entire_reposition_process(::user::mouse *)
   {
      if (!m_pacmewindowingjammywaylandwindow) return false;
      defer_release_mouse_capture();
      m_pacmeuserinteractionMouseCapture.release();
      m_pacmewindowingjammywaylandwindow->start_move();
      return true;
   }
   bool window::defer_perform_entire_resizing_process(const ::experience::e_frame & frame, ::user::mouse *)
   {
      if (!m_pacmewindowingjammywaylandwindow) return false;
      unsigned edge = 0;
      if (frame & ::experience::e_frame_sizing_left) edge |= 4;
      if (frame & ::experience::e_frame_sizing_right) edge |= 8;
      if (frame & ::experience::e_frame_sizing_top) edge |= 1;
      if (frame & ::experience::e_frame_sizing_bottom) edge |= 2;
      if (!edge || (edge & 3) == 3 || (edge & 12) == 12) return false;
      defer_release_mouse_capture();
      m_pacmeuserinteractionMouseCapture.release();
      m_pacmewindowingjammywaylandwindow->start_resize(edge); return true;
   }
   bool window::should_create_as_popup(::acme_windowing_jammy_wayland::window * & parent, int & anchor_x, int & anchor_y)
   {
      auto interaction = user_interaction();
      if (!interaction || (!interaction->is_menu() && !interaction->m_bToolWindow))
         return false;
      ::cast<::acme_windowing_jammy_wayland::window> powner = owner_window();
      if (!powner || !powner->m_pacmewindowingjammywaylandwindow || !powner->m_visible)
         return false;
      parent = powner;
      anchor_x = m_pointWindow.x;
      anchor_y = m_pointWindow.y;
      return true;
   }
   void window::defer_show_system_menu(::user::mouse * pmouse)
   {
   }
   void window::window_update_screen() { if (m_pgraphicsthread) m_pgraphicsthread->post_redraw(); }


} // namespace windowing_jammy_wayland



