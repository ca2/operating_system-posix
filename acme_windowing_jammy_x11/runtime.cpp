#include "platform.h"
#include "runtime.h"
#include "runtime_impl.h"

#define pointer x11_pointer
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xatom.h>
#include <X11/XKBlib.h>
#include <X11/cursorfont.h>
#include <X11/extensions/Xrandr.h>
#undef pointer
#ifdef FREEBSD
#include <dev/evdev/input-event-codes.h>
#else
#include <linux/input-event-codes.h>
#endif
#include <sys/eventfd.h>
#include <unistd.h>

#include <algorithm>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <future>
#include <mutex>
#include <stdexcept>

#ifdef __BSD__
void discover_bsd_x11_session_environment();
#endif


namespace acme_windowing_jammy_x11
{

   namespace
   {

      std::once_flag g_x11_init_threads_once;

      int x11_nonfatal_error_handler(Display * dpy, XErrorEvent * err)
      {
         char buffer[256] = {};
         XGetErrorText(dpy, err->error_code, buffer, sizeof(buffer));
         std::fprintf(stderr, "X11 error: %s (opcode=%d.%d, resource=0x%lx)\n",
            buffer, err->request_code, err->minor_code, err->resourceid);
         return 0;
      }

      template<class Function, class... Args>
      void notify(Function & function, Args &&... args)
      {
         if (!function) return;
         try
         {
            function(std::forward<Args>(args)...);
         }
         catch (...)
         {
            std::fprintf(stderr, "X11 event: application callback failed\n");
         }
      }

      window_base::impl * find_window(runtime::impl * s, Window handle)
      {
         const auto found = s->windows.find(static_cast<x11_window_handle>(handle));
         return found == s->windows.end() ? nullptr : found->m_element2;
      }

      void release_keyboard_keys(runtime::impl * s)
      {
         if (s->focused_window)
         {
            for (const auto & key : s->pressed_keys)
            {
               notify(s->focused_window->events.key, key.m_element1, key.m_element2, false, ::string{}, false);
            }
         }
         s->pressed_keys.clear();
      }

      void set_borderless_hints(runtime::impl * s, Window xwin)
      {
         struct motif_wm_hints
         {
            unsigned long flags;
            unsigned long functions;
            unsigned long decorations;
            long input_mode;
            unsigned long status;
         };
         motif_wm_hints hints = {};
         hints.flags = 2; // MWM_HINTS_DECORATIONS
         hints.decorations = 0;
         XChangeProperty(s->display, xwin, s->atom_motif_wm_hints, s->atom_motif_wm_hints, 32,
            PropModeReplace, reinterpret_cast<const unsigned char *>(&hints), 5);
      }

      void set_window_title_native(runtime::impl * s, Window xwin, const ::string & title)
      {
         XStoreName(s->display, xwin, title.c_str());
         XChangeProperty(s->display, xwin, s->atom_net_wm_name, s->atom_utf8_string, 8,
            PropModeReplace, reinterpret_cast<const unsigned char *>(title.c_str()),
            static_cast<int>(title.size()));
      }

      bool read_workarea(runtime::impl * s, rectangle & workarea)
      {
         Atom actual_type = None;
         int actual_format = 0;
         unsigned long nitems = 0;
         unsigned long bytes_after = 0;
         unsigned char * data = nullptr;
         if (XGetWindowProperty(s->display, s->root, s->atom_net_workarea, 0, 4, False,
            XA_CARDINAL, &actual_type, &actual_format, &nitems, &bytes_after, &data) != Success)
         {
            return false;
         }
         bool ok = false;
         if (actual_type == XA_CARDINAL && actual_format == 32 && nitems >= 4 && data)
         {
            const auto * vals = reinterpret_cast<const long *>(data);
            if (vals[2] > 0 && vals[3] > 0)
            {
               workarea = {
                  static_cast<int>(vals[0]),
                  static_cast<int>(vals[1]),
                  static_cast<int>(vals[2]),
                  static_cast<int>(vals[3])
               };
               ok = true;
            }
         }
         if (data) XFree(data);
         return ok;
      }

      rectangle intersect_rect(const rectangle & a, const rectangle & b)
      {
         const int left = std::max(a.x, b.x);
         const int top = std::max(a.y, b.y);
         const int right = std::min(a.x + a.width, b.x + b.width);
         const int bottom = std::min(a.y + a.height, b.y + b.height);
         if (right <= left || bottom <= top) return a;
         return {left, top, right - left, bottom - top};
      }

   } // namespace

   void runtime::impl::reload_keymap()
   {
      if (!xkb) return;

      xkb_rule_names names = {};
      ::string rules_buf, model_buf, layout_buf, variant_buf, options_buf;

      if (atom_xkb_rules_names != None)
      {
         Atom actual_type = None;
         int actual_format = 0;
         unsigned long nitems = 0;
         unsigned long bytes_after = 0;
         unsigned char * data = nullptr;
         if (XGetWindowProperty(display, root, atom_xkb_rules_names, 0, 1024, False,
            XA_STRING, &actual_type, &actual_format, &nitems, &bytes_after, &data) == Success
            && actual_type == XA_STRING && actual_format == 8 && nitems > 0 && data)
         {
            const char * ptr = reinterpret_cast<const char *>(data);
            const char * end = ptr + nitems;
            ::string * fields[5] = {&rules_buf, &model_buf, &layout_buf, &variant_buf, &options_buf};
            for (int i = 0; i < 5 && ptr < end; ++i)
            {
               const char * nul = static_cast<const char *>(std::memchr(ptr, '\0', static_cast<size_t>(end - ptr)));
               const size_t len = nul ? static_cast<size_t>(nul - ptr) : static_cast<size_t>(end - ptr);
               fields[i]->assign(ptr, len);
               ptr = nul ? (nul + 1) : end;
            }
            if (rules_buf.has_character()) names.rules = rules_buf.c_str();
            if (model_buf.has_character()) names.model = model_buf.c_str();
            if (layout_buf.has_character()) names.layout = layout_buf.c_str();
            if (variant_buf.has_character()) names.variant = variant_buf.c_str();
            if (options_buf.has_character()) names.options = options_buf.c_str();
         }
         if (data) XFree(data);
      }

      xkb_keymap * compiled = xkb_keymap_new_from_names(xkb, &names, XKB_KEYMAP_COMPILE_NO_FLAGS);
      if (!compiled)
      {
         xkb_rule_names fallback = {};
         compiled = xkb_keymap_new_from_names(xkb, &fallback, XKB_KEYMAP_COMPILE_NO_FLAGS);
      }
      if (!compiled) return;

      release_keyboard_keys(this);
      if (keyboard_state) xkb_state_unref(keyboard_state);
      if (keymap) xkb_keymap_unref(keymap);
      keymap = compiled;
      keyboard_state = xkb_state_new(keymap);
      sync_xkb_state();
   }

   void runtime::impl::sync_xkb_state()
   {
      if (!has_xkb || !keyboard_state) return;
      XkbStateRec st = {};
      if (XkbGetState(display, XkbUseCoreKbd, &st) == Success)
      {
         xkb_state_update_mask(keyboard_state,
            st.base_mods, st.latched_mods, st.locked_mods,
            st.base_group, st.latched_group, st.locked_group);
      }
   }

   void runtime::impl::destroy_native_window(x11_window_handle handle, void * gc_handle)
   {
      if (!display) return;
      auto it = windows.find(handle);
      if (it != windows.end())
      {
         if (focused_window == it->m_element2)
         {
            pressed_keys.clear();
            focused_window = nullptr;
         }
         windows.erase(it);
      }
      if (gc_handle)
      {
         XFreeGC(display, static_cast<GC>(gc_handle));
      }
      if (handle)
      {
         XDestroyWindow(display, static_cast<Window>(handle));
         XFlush(display);
      }
   }

   void runtime::impl::handle_event(void * raw_event)
   {
      auto & ev = *static_cast<XEvent *>(raw_event);

      if (has_xkb && ev.type == xkb_event_base)
      {
         auto * xkb_ev = reinterpret_cast<XkbEvent *>(&ev);
         if (xkb_ev->any.xkb_type == XkbStateNotify && keyboard_state)
         {
            const auto & st = xkb_ev->state;
            xkb_state_update_mask(keyboard_state,
               st.base_mods, st.latched_mods, st.locked_mods,
               st.base_group, st.latched_group, st.locked_group);
         }
         else if (xkb_ev->any.xkb_type == XkbNewKeyboardNotify || xkb_ev->any.xkb_type == XkbMapNotify)
         {
            reload_keymap();
         }
         return;
      }

      switch (ev.type)
      {
      case SelectionRequest:
         clipboard_selection.handle_selection_request(&ev);
         return;

      case SelectionClear:
         clipboard_selection.handle_selection_clear();
         return;

      case ClientMessage:
      {
         if (ev.xclient.message_type == atom_wm_protocols && ev.xclient.format == 32)
         {
            const Atom protocol = static_cast<Atom>(ev.xclient.data.l[0]);
            if (protocol == atom_wm_delete_window)
            {
               if (auto w = find_window(this, ev.xclient.window))
               {
                  notify(w->events.close);
               }
            }
            else if (protocol == atom_net_wm_ping)
            {
               ev.xclient.window = root;
               XSendEvent(display, root, False, SubstructureRedirectMask | SubstructureNotifyMask, &ev);
               XFlush(display);
            }
         }
         return;
      }

      case ConfigureNotify:
      {
         auto w = find_window(this, ev.xconfigure.window);
         if (!w) return;
         int abs_x = ev.xconfigure.x;
         int abs_y = ev.xconfigure.y;
         if (!ev.xconfigure.send_event)
         {
            Window child = None;
            XTranslateCoordinates(display, static_cast<Window>(w->xwindow), static_cast<Window>(root),
               0, 0, &abs_x, &abs_y, &child);
         }
         const bool changed = !w->configured
            || w->x != abs_x || w->y != abs_y
            || w->width != ev.xconfigure.width || w->height != ev.xconfigure.height;
         w->x = abs_x;
         w->y = abs_y;
         w->width = ev.xconfigure.width;
         w->height = ev.xconfigure.height;
         w->configured = true;
         if (changed && w->width > 0 && w->height > 0)
         {
            notify(w->events.configure, w->x, w->y, w->width, w->height);
         }
         return;
      }

      case Expose:
      {
         if (ev.xexpose.count == 0)
         {
            if (auto w = find_window(this, ev.xexpose.window))
            {
               w->blit_cached_frame();
            }
         }
         return;
      }

      case MotionNotify:
      {
         while (XCheckTypedWindowEvent(display, ev.xmotion.window, MotionNotify, &ev)) {}
         if (auto w = find_window(this, ev.xmotion.window))
         {
            notify(w->events.motion,
               static_cast<double>(ev.xmotion.x),
               static_cast<double>(ev.xmotion.y),
               static_cast<double>(ev.xmotion.x_root),
               static_cast<double>(ev.xmotion.y_root));
         }
         return;
      }

      case ButtonPress:
      case ButtonRelease:
      {
         auto w = find_window(this, ev.xbutton.window);
         if (!w) return;
         const bool pressed = (ev.type == ButtonPress);
         if (ev.xbutton.button == Button4 || ev.xbutton.button == Button5)
         {
            if (pressed)
            {
               notify(w->events.scroll,
                  ev.xbutton.button == Button4 ? -10.0 : 10.0,
                  static_cast<double>(ev.xbutton.x),
                  static_cast<double>(ev.xbutton.y),
                  static_cast<double>(ev.xbutton.x_root),
                  static_cast<double>(ev.xbutton.y_root));
            }
            return;
         }
         uint32_t linux_button = 0;
         if (ev.xbutton.button == Button1) linux_button = BTN_LEFT;
         else if (ev.xbutton.button == Button2) linux_button = BTN_MIDDLE;
         else if (ev.xbutton.button == Button3) linux_button = BTN_RIGHT;
         else return;

         notify(w->events.button, linux_button, pressed,
            static_cast<double>(ev.xbutton.x),
            static_cast<double>(ev.xbutton.y),
            static_cast<double>(ev.xbutton.x_root),
            static_cast<double>(ev.xbutton.y_root));
         return;
      }

      case KeyPress:
      case KeyRelease:
      {
         auto w = find_window(this, ev.xkey.window);
         if (!w || !w->events.key) return;

         const bool pressed = (ev.type == KeyPress);
         const uint32_t x11_keycode = ev.xkey.keycode;
         const uint32_t evdev_code = x11_keycode >= 8 ? (x11_keycode - 8) : x11_keycode;

         uint32_t symbol = XKB_KEY_NoSymbol;
         char text[128] = {};
         bool shortcut = false;

         if (keyboard_state)
         {
            const uint32_t event_group = (ev.xkey.state >> 13) & 3u;
            if (keymap && event_group >= xkb_keymap_num_layouts(keymap))
            {
               reload_keymap();
            }
            if (keyboard_state)
            {
               // Always reflect the exact modifier mask and XKB group carried by this XKeyEvent
               // so per-window or live KDE layout switches (e.g. br -> dk) take effect immediately.
               xkb_state_update_mask(keyboard_state, ev.xkey.state & 0xFFu, 0, 0, 0, 0, event_group);
               xkb_state_key_get_utf8(keyboard_state, x11_keycode, text, sizeof(text));
               symbol = xkb_state_key_get_one_sym(keyboard_state, x11_keycode);

               const char * shortcut_modifiers[] = {XKB_MOD_NAME_CTRL, XKB_MOD_NAME_ALT, XKB_MOD_NAME_LOGO};
               shortcut = std::any_of(std::begin(shortcut_modifiers), std::end(shortcut_modifiers),
                  [this](const char * modifier) {
                     return xkb_state_mod_name_is_active(keyboard_state, modifier, XKB_STATE_MODS_EFFECTIVE) > 0;
                  });
            }
         }
         else
         {
            KeySym ks = NoSymbol;
            int len = XLookupString(&ev.xkey, text, sizeof(text) - 1, &ks, nullptr);
            if (len >= 0 && len < static_cast<int>(sizeof(text))) text[len] = '\0';
            symbol = static_cast<uint32_t>(ks);
            shortcut = (ev.xkey.state & (ControlMask | Mod1Mask | Mod4Mask)) != 0;
         }

         if (pressed)
         {
            pressed_keys[evdev_code] = symbol;
         }
         else if (auto it = pressed_keys.find(evdev_code); it != pressed_keys.end())
         {
            symbol = it->m_element2;
            pressed_keys.erase(it);
         }

         const auto first_byte = static_cast<unsigned char>(text[0]);
         const bool control_character = (first_byte > 0 && first_byte < 0x20) || first_byte == 0x7f;
         notify(w->events.key, evdev_code, symbol, pressed, ::string(text),
            pressed && !shortcut && !control_character);
         return;
      }

      case FocusIn:
      {
         if (ev.xfocus.detail == NotifyPointer || ev.xfocus.detail == NotifyPointerRoot
            || ev.xfocus.detail == NotifyInferior || ev.xfocus.detail == NotifyDetailNone)
            return;
         auto w = find_window(this, ev.xfocus.window);
         if (!w || w->focused) return;
         if (focused_window && focused_window != w)
         {
            release_keyboard_keys(this);
            focused_window->focused = false;
            notify(focused_window->events.focus, false);
         }
         focused_window = w;
         w->focused = true;
         sync_xkb_state();
         notify(w->events.focus, true);
         return;
      }

      case FocusOut:
      {
         if (ev.xfocus.detail == NotifyPointer || ev.xfocus.detail == NotifyPointerRoot
            || ev.xfocus.detail == NotifyInferior || ev.xfocus.detail == NotifyDetailNone)
            return;
         auto w = find_window(this, ev.xfocus.window);
         if (!w || !w->focused) return;
         if (focused_window == w)
         {
            release_keyboard_keys(this);
            focused_window = nullptr;
         }
         w->focused = false;
         notify(w->events.focus, false);
         return;
      }

      case MappingNotify:
      {
         XRefreshKeyboardMapping(&ev.xmapping);
         if (ev.xmapping.request == MappingKeyboard || ev.xmapping.request == MappingModifier)
         {
            reload_keymap();
         }
         return;
      }

      default:
         return;
      }
   }

   runtime::runtime() : state(allocateø impl())
   {
      std::call_once(g_x11_init_threads_once, [] {
         XInitThreads();
         XSetErrorHandler(x11_nonfatal_error_handler);
      });

      auto s = state.get();
      s->owner = this;
#ifdef __BSD__
      discover_bsd_x11_session_environment();
#endif
      s->display = XOpenDisplay(nullptr);
      if (!s->display) throw std::runtime_error("Cannot connect to X11 display");

      s->screen = DefaultScreen(s->display);
      s->root = static_cast<x11_window_handle>(RootWindow(s->display, s->screen));

      XVisualInfo vinfo = {};
      if (XMatchVisualInfo(s->display, s->screen, 32, TrueColor, &vinfo))
      {
         s->visual = vinfo.visual;
         s->depth = 32;
         s->colormap = XCreateColormap(s->display, static_cast<Window>(s->root), vinfo.visual, AllocNone);
         s->owns_colormap = true;
         s->has_argb32 = true;
      }
      else
      {
         s->visual = DefaultVisual(s->display, s->screen);
         s->depth = DefaultDepth(s->display, s->screen);
         s->colormap = DefaultColormap(s->display, s->screen);
         s->owns_colormap = false;
         s->has_argb32 = false;
      }

      s->cursor_default = XCreateFontCursor(s->display, XC_left_ptr);

      s->atom_wm_protocols = XInternAtom(s->display, "WM_PROTOCOLS", False);
      s->atom_wm_delete_window = XInternAtom(s->display, "WM_DELETE_WINDOW", False);
      s->atom_net_wm_ping = XInternAtom(s->display, "_NET_WM_PING", False);
      s->atom_net_wm_name = XInternAtom(s->display, "_NET_WM_NAME", False);
      s->atom_net_wm_pid = XInternAtom(s->display, "_NET_WM_PID", False);
      s->atom_utf8_string = XInternAtom(s->display, "UTF8_STRING", False);
      s->atom_motif_wm_hints = XInternAtom(s->display, "_MOTIF_WM_HINTS", False);
      s->atom_net_wm_window_type = XInternAtom(s->display, "_NET_WM_WINDOW_TYPE", False);
      s->atom_net_wm_window_type_normal = XInternAtom(s->display, "_NET_WM_WINDOW_TYPE_NORMAL", False);
      s->atom_net_wm_window_type_popup_menu = XInternAtom(s->display, "_NET_WM_WINDOW_TYPE_POPUP_MENU", False);
      s->atom_net_wm_window_type_utility = XInternAtom(s->display, "_NET_WM_WINDOW_TYPE_UTILITY", False);
      s->atom_net_wm_state = XInternAtom(s->display, "_NET_WM_STATE", False);
      s->atom_net_wm_state_maximized_vert = XInternAtom(s->display, "_NET_WM_STATE_MAXIMIZED_VERT", False);
      s->atom_net_wm_state_maximized_horz = XInternAtom(s->display, "_NET_WM_STATE_MAXIMIZED_HORZ", False);
      s->atom_net_wm_state_fullscreen = XInternAtom(s->display, "_NET_WM_STATE_FULLSCREEN", False);
      s->atom_net_wm_state_skip_taskbar = XInternAtom(s->display, "_NET_WM_STATE_SKIP_TASKBAR", False);
      s->atom_net_wm_state_skip_pager = XInternAtom(s->display, "_NET_WM_STATE_SKIP_PAGER", False);
      s->atom_net_wm_moveresize = XInternAtom(s->display, "_NET_WM_MOVERESIZE", False);
      s->atom_net_active_window = XInternAtom(s->display, "_NET_ACTIVE_WINDOW", False);
      s->atom_net_workarea = XInternAtom(s->display, "_NET_WORKAREA", False);
      s->atom_xkb_rules_names = XInternAtom(s->display, "_XKB_RULES_NAMES", True);

      s->xkb = xkb_context_new(XKB_CONTEXT_NO_FLAGS);
      int xkb_opcode = 0, xkb_error = 0, xkb_major = XkbMajorVersion, xkb_minor = XkbMinorVersion;
      if (XkbQueryExtension(s->display, &xkb_opcode, &s->xkb_event_base, &xkb_error, &xkb_major, &xkb_minor))
      {
         s->has_xkb = true;
         XkbSelectEvents(s->display, XkbUseCoreKbd,
            XkbStateNotifyMask | XkbNewKeyboardNotifyMask | XkbMapNotifyMask,
            XkbStateNotifyMask | XkbNewKeyboardNotifyMask | XkbMapNotifyMask);
         Bool detectable = False;
         XkbSetDetectableAutoRepeat(s->display, True, &detectable);
      }
      s->reload_keymap();

      s->clipboard_selection.initialize(s->display, s->root);

      s->wake = eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC);
      if (s->wake < 0)
      {
         throw std::runtime_error("Cannot create X11 runtime wake eventfd");
      }

      s->thread = std::thread([s] { s->loop(); });
   }

   runtime::~runtime() = default;

   runtime::impl::~impl()
   {
      running = false;
      if (wake >= 0)
      {
         uint64_t value = 1;
         (void)write(wake, &value, sizeof(value));
      }
      if (thread.joinable()) thread.join();

      clipboard_selection.clear();
      if (keyboard_state) xkb_state_unref(keyboard_state);
      if (keymap) xkb_keymap_unref(keymap);
      if (xkb) xkb_context_unref(xkb);

      if (display)
      {
         if (cursor_default) XFreeCursor(display, cursor_default);
         if (owns_colormap && colormap) XFreeColormap(display, colormap);
         XCloseDisplay(display);
         display = nullptr;
      }
      if (wake >= 0)
      {
         close(wake);
         wake = -1;
      }
   }

   bool runtime::is_current() const { return state->thread.get_id() == std::this_thread::get_id(); }
   bool runtime::connected() const { return state->running; }
   _XDisplay * runtime::display() const { return state->display; }
   x11_window_handle runtime::root_window() const { return state->root; }

   void runtime::post(::function<void()> job)
   {
      {
         std::lock_guard<std::mutex> lock(state->mutex);
         if (!state->running) return;
         state->jobs.push_back(std::move(job));
      }
      uint64_t value = 1;
      (void)write(state->wake, &value, sizeof(value));
   }

   void runtime::send(::function<void()> job)
   {
      if (is_current())
      {
         job();
         return;
      }
      if (!state->running) return;
      std::promise<void> done;
      auto future = done.get_future();
      {
         std::lock_guard<std::mutex> lock(state->mutex);
         if (!state->running) return;
         state->jobs.push_back([fn = std::move(job), &done]() mutable {
            try
            {
               fn();
               done.set_value();
            }
            catch (...)
            {
               done.set_exception(std::current_exception());
            }
         });
      }
      uint64_t value = 1;
      (void)write(state->wake, &value, sizeof(value));
      future.get();
   }

   ::array<output> runtime::outputs()
   {
      ::array<output> result;
      send([this, &result] {
         auto s = state.get();
         rectangle workarea = {};
         const bool has_workarea = read_workarea(s, workarea);

         int rr_event = 0, rr_error = 0;
         if (XRRQueryExtension(s->display, &rr_event, &rr_error))
         {
            XRRScreenResources * res = XRRGetScreenResourcesCurrent(s->display, static_cast<Window>(s->root));
            if (!res) res = XRRGetScreenResources(s->display, static_cast<Window>(s->root));
            if (res)
            {
               for (int i = 0; i < res->noutput; ++i)
               {
                  XRROutputInfo * oinfo = XRRGetOutputInfo(s->display, res, res->outputs[i]);
                  if (!oinfo) continue;
                  if (oinfo->connection == RR_Connected && oinfo->crtc != None)
                  {
                     XRRCrtcInfo * crtc = XRRGetCrtcInfo(s->display, res, oinfo->crtc);
                     if (crtc && crtc->width > 0 && crtc->height > 0)
                     {
                        output out;
                        out.bounds = {crtc->x, crtc->y, static_cast<int>(crtc->width), static_cast<int>(crtc->height)};
                        out.workspace = has_workarea ? intersect_rect(out.bounds, workarea) : out.bounds;
                        out.scale = 1;
                        if (oinfo->name && oinfo->nameLen > 0)
                           out.name.assign(oinfo->name, oinfo->nameLen);
                        result.add(out);
                     }
                     if (crtc) XRRFreeCrtcInfo(crtc);
                  }
                  XRRFreeOutputInfo(oinfo);
               }
               XRRFreeScreenResources(res);
            }
         }

         if (result.is_empty())
         {
            output fallback;
            fallback.bounds = {0, 0, DisplayWidth(s->display, s->screen), DisplayHeight(s->display, s->screen)};
            fallback.workspace = has_workarea ? intersect_rect(fallback.bounds, workarea) : fallback.bounds;
            fallback.scale = 1;
            fallback.name = "default";
            result.add(fallback);
         }
      });
      return result;
   }

   bool runtime::query_pointer(int & root_x, int & root_y)
   {
      bool ok = false;
      send([this, &root_x, &root_y, &ok] {
         auto s = state.get();
         Window root_ret = None, child_ret = None;
         int rx = 0, ry = 0, wx = 0, wy = 0;
         unsigned int mask = 0;
         if (XQueryPointer(s->display, static_cast<Window>(s->root), &root_ret, &child_ret, &rx, &ry, &wx, &wy, &mask))
         {
            root_x = rx;
            root_y = ry;
            ok = true;
         }
      });
      return ok;
   }

   ::pointer<window_base> runtime::create_window(int x, int y, int width, int height,
      const ::string & title, const ::string & appId, callbacks events)
   {
      auto w = allocateø window_base::impl();
      w->display = this;
      w->events = std::move(events);
      w->x = x;
      w->y = y;
      w->width = std::max(1, width);
      w->height = std::max(1, height);
      w->is_popup = false;

      auto * raw_w = w.get();
      send([this, w, raw_w, title, appId] {
         auto s = state.get();
         XSetWindowAttributes attrs = {};
         attrs.colormap = s->colormap;
         attrs.background_pixel = 0;
         attrs.border_pixel = 0;
         attrs.bit_gravity = NorthWestGravity;
         attrs.event_mask = ExposureMask | StructureNotifyMask | FocusChangeMask
            | KeyPressMask | KeyReleaseMask
            | ButtonPressMask | ButtonReleaseMask | PointerMotionMask
            | EnterWindowMask | LeaveWindowMask | PropertyChangeMask;

         Window xwin = XCreateWindow(s->display, static_cast<Window>(s->root),
            w->x, w->y, static_cast<unsigned int>(w->width), static_cast<unsigned int>(w->height),
            0, s->depth, InputOutput, static_cast<Visual *>(s->visual),
            CWColormap | CWBackPixel | CWBorderPixel | CWBitGravity | CWEventMask, &attrs);
         if (!xwin) throw std::runtime_error("XCreateWindow failed");

         w->xwindow = static_cast<x11_window_handle>(xwin);
         w->gc = XCreateGC(s->display, xwin, 0, nullptr);
         if (s->cursor_default) XDefineCursor(s->display, xwin, s->cursor_default);

         set_borderless_hints(s, xwin);

         Atom protocols[2] = {s->atom_wm_delete_window, s->atom_net_wm_ping};
         XSetWMProtocols(s->display, xwin, protocols, 2);

         XChangeProperty(s->display, xwin, s->atom_net_wm_window_type, XA_ATOM, 32,
            PropModeReplace, reinterpret_cast<const unsigned char *>(&s->atom_net_wm_window_type_normal), 1);

         unsigned long pid = static_cast<unsigned long>(getpid());
         XChangeProperty(s->display, xwin, s->atom_net_wm_pid, XA_CARDINAL, 32,
            PropModeReplace, reinterpret_cast<const unsigned char *>(&pid), 1);

         if (appId.has_character())
         {
            XClassHint * ch = XAllocClassHint();
            if (ch)
            {
               ch->res_name = const_cast<char *>(appId.c_str());
               ch->res_class = const_cast<char *>(appId.c_str());
               XSetClassHint(s->display, xwin, ch);
               XFree(ch);
            }
         }

         if (title.has_character()) set_window_title_native(s, xwin, title);

         XSizeHints * sh = XAllocSizeHints();
         if (sh)
         {
            sh->flags = PSize;
            sh->width = w->width;
            sh->height = w->height;
            if (w->x != 0 || w->y != 0)
            {
               sh->flags |= USPosition | PPosition;
               sh->x = w->x;
               sh->y = w->y;
            }
            XSetWMNormalHints(s->display, xwin, sh);
            XFree(sh);
         }

         s->windows[w->xwindow] = raw_w;
         w->visible = true;
         w->configured = true;
         XMapWindow(s->display, xwin);
         XFlush(s->display);
      });

      return allocateø window_base(w);
   }

   ::pointer<window_base> runtime::create_popup(window_base * parent,
      int x, int y, int width, int height, callbacks events)
   {
      auto w = allocateø window_base::impl();
      w->display = this;
      w->events = std::move(events);
      w->x = x;
      w->y = y;
      w->width = std::max(1, width);
      w->height = std::max(1, height);
      w->is_popup = true;

      x11_window_handle parent_handle = parent ? parent->handle() : 0;

      auto * raw_w = w.get();
      send([this, w, raw_w, parent_handle] {
         auto s = state.get();
         XSetWindowAttributes attrs = {};
         attrs.colormap = s->colormap;
         attrs.background_pixel = 0;
         attrs.border_pixel = 0;
         attrs.override_redirect = True;
         attrs.save_under = True;
         attrs.bit_gravity = NorthWestGravity;
         attrs.event_mask = ExposureMask | StructureNotifyMask | FocusChangeMask
            | KeyPressMask | KeyReleaseMask
            | ButtonPressMask | ButtonReleaseMask | PointerMotionMask
            | EnterWindowMask | LeaveWindowMask;

         Window xwin = XCreateWindow(s->display, static_cast<Window>(s->root),
            w->x, w->y, static_cast<unsigned int>(w->width), static_cast<unsigned int>(w->height),
            0, s->depth, InputOutput, static_cast<Visual *>(s->visual),
            CWColormap | CWBackPixel | CWBorderPixel | CWOverrideRedirect | CWSaveUnder | CWBitGravity | CWEventMask,
            &attrs);
         if (!xwin) throw std::runtime_error("XCreateWindow popup failed");

         w->xwindow = static_cast<x11_window_handle>(xwin);
         w->gc = XCreateGC(s->display, xwin, 0, nullptr);
         if (s->cursor_default) XDefineCursor(s->display, xwin, s->cursor_default);

         XChangeProperty(s->display, xwin, s->atom_net_wm_window_type, XA_ATOM, 32,
            PropModeReplace, reinterpret_cast<const unsigned char *>(&s->atom_net_wm_window_type_popup_menu), 1);

         if (parent_handle)
         {
            XSetTransientForHint(s->display, xwin, static_cast<Window>(parent_handle));
         }

         s->windows[w->xwindow] = raw_w;
         w->visible = true;
         w->configured = true;
         XMapRaised(s->display, xwin);
         XFlush(s->display);
      });

      return allocateø window_base(w);
   }

   bool runtime::set_clipboard_text(const ::scoped_string & text)
   {
      bool ok = false;
      const ::string copy(text);
      send([this, &copy, &ok] { ok = state->clipboard_selection.set_text(copy); });
      return ok;
   }

   bool runtime::get_clipboard_text(::string & text)
   {
      bool ok = false;
      send([this, &text, &ok] { ok = state->clipboard_selection.get_text(text); });
      return ok;
   }

   bool runtime::has_clipboard_text()
   {
      bool ok = false;
      send([this, &ok] { ok = state->clipboard_selection.has_text(); });
      return ok;
   }

   bool runtime::get_clipboard_png(::memory & png)
   {
      bool ok = false;
      send([this, &png, &ok] { ok = state->clipboard_selection.get_png(png); });
      return ok;
   }

   bool runtime::has_clipboard_png()
   {
      bool ok = false;
      send([this, &ok] { ok = state->clipboard_selection.has_png(); });
      return ok;
   }

   bool runtime::has_clipboard_file_list()
   {
      bool ok = false;
      send([this, &ok] { ok = state->clipboard_selection.has_file_list(); });
      return ok;
   }

   bool runtime::set_clipboard_file_list(const ::scoped_string & uris, const ::scoped_string & gnome)
   {
      bool ok = false;
      const ::string u(uris);
      const ::string g(gnome);
      send([this, &u, &g, &ok] { ok = state->clipboard_selection.set_file_list(u, g); });
      return ok;
   }

   bool runtime::get_clipboard_file_list(::string & text, bool gnome)
   {
      bool ok = false;
      send([this, &text, gnome, &ok] { ok = state->clipboard_selection.get_file_list(text, gnome); });
      return ok;
   }

} // namespace acme_windowing_jammy_x11
