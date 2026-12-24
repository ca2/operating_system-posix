#pragma once


#include "acme_windowing_jammy_x11/runtime.h"
#include "acme_windowing_jammy_x11/clipboard.h"
#include "acme_windowing_jammy_x11/window_base_impl.h"

#include <xkbcommon/xkbcommon.h>
#include <atomic>
#include <deque>
#include <mutex>
#include <thread>


namespace acme_windowing_jammy_x11
{

   struct runtime::impl :
      virtual public ::particle
   {
      runtime * owner = nullptr;
      _XDisplay * display = nullptr;
      int screen = 0;
      x11_window_handle root = 0;
      void * visual = nullptr;
      int depth = 24;
      unsigned long colormap = 0;
      bool owns_colormap = false;
      bool has_argb32 = false;
      unsigned long cursor_default = 0;

      // EWMH / ICCCM / Motif atoms
      unsigned long atom_wm_protocols = 0;
      unsigned long atom_wm_delete_window = 0;
      unsigned long atom_net_wm_ping = 0;
      unsigned long atom_net_wm_name = 0;
      unsigned long atom_net_wm_pid = 0;
      unsigned long atom_utf8_string = 0;
      unsigned long atom_motif_wm_hints = 0;
      unsigned long atom_net_wm_window_type = 0;
      unsigned long atom_net_wm_window_type_normal = 0;
      unsigned long atom_net_wm_window_type_popup_menu = 0;
      unsigned long atom_net_wm_window_type_utility = 0;
      unsigned long atom_net_wm_state = 0;
      unsigned long atom_net_wm_state_maximized_vert = 0;
      unsigned long atom_net_wm_state_maximized_horz = 0;
      unsigned long atom_net_wm_state_fullscreen = 0;
      unsigned long atom_net_wm_state_skip_taskbar = 0;
      unsigned long atom_net_wm_state_skip_pager = 0;
      unsigned long atom_net_wm_moveresize = 0;
      unsigned long atom_net_active_window = 0;
      unsigned long atom_net_workarea = 0;
      unsigned long atom_xkb_rules_names = 0;

      // XKB
      bool has_xkb = false;
      int xkb_event_base = 0;
      xkb_context * xkb = nullptr;
      xkb_keymap * keymap = nullptr;
      xkb_state * keyboard_state = nullptr;

      window_base::impl * focused_window = nullptr;
      ::map<uint32_t, uint32_t> pressed_keys;
      ::map<x11_window_handle, window_base::impl *> windows;

      x11_clipboard clipboard_selection;

      std::thread thread;
      std::atomic<bool> running{true};
      int wake = -1;
      std::mutex mutex;
      std::deque<::function<void()>> jobs;

      ~impl() override;

      void drain();
      void loop();
      void handle_event(void * xevent);
      void reload_keymap();
      void sync_xkb_state();
      void destroy_native_window(x11_window_handle handle, void * gc_handle);
   };

} // namespace acme_windowing_jammy_x11
