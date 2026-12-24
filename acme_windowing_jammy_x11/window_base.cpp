#include "platform.h"
#include "window_base.h"
#include "window_base_impl.h"
#include "runtime_impl.h"

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xatom.h>
#include <X11/cursorfont.h>
#include <algorithm>
#include <cstring>


namespace acme_windowing_jammy_x11
{

   namespace
   {

      void send_wm_state(runtime::impl * s, Window xwin, bool enable, Atom state1, Atom state2 = None)
      {
         XEvent ev = {};
         ev.xclient.type = ClientMessage;
         ev.xclient.window = xwin;
         ev.xclient.message_type = s->atom_net_wm_state;
         ev.xclient.format = 32;
         ev.xclient.data.l[0] = enable ? 1 : 0; // _NET_WM_STATE_ADD / _NET_WM_STATE_REMOVE
         ev.xclient.data.l[1] = static_cast<long>(state1);
         ev.xclient.data.l[2] = static_cast<long>(state2);
         ev.xclient.data.l[3] = 1; // Normal application source
         XSendEvent(s->display, static_cast<Window>(s->root), False,
            SubstructureRedirectMask | SubstructureNotifyMask, &ev);
      }

      long resize_direction_from_edges(uint32_t edges)
      {
         // Bitmask: 1=top, 2=bottom, 4=left, 8=right -> EWMH _NET_WM_MOVERESIZE_*
         switch (edges)
         {
         case 1 | 4: return 0; // TOPLEFT
         case 1:     return 1; // TOP
         case 1 | 8: return 2; // TOPRIGHT
         case 8:     return 3; // RIGHT
         case 2 | 8: return 4; // BOTTOMRIGHT
         case 2:     return 5; // BOTTOM
         case 2 | 4: return 6; // BOTTOMLEFT
         case 4:     return 7; // LEFT
         default:    return -1;
         }
      }

   } // namespace

   void window_base::impl::blit_pixels(const void * pixels, int w, int h, int stride)
   {
      if (!display || !xwindow || !gc || !pixels || w <= 0 || h <= 0 || stride <= 0) return;
      auto s = display->state.get();
      if (!s || !s->display) return;

      XImage * ximg = XCreateImage(s->display, static_cast<Visual *>(s->visual),
         static_cast<unsigned int>(s->depth), ZPixmap, 0, nullptr,
         static_cast<unsigned int>(w), static_cast<unsigned int>(h), 32, stride);
      if (!ximg) return;
      ximg->byte_order = LSBFirst;
      ximg->bitmap_bit_order = LSBFirst;
      ximg->data = const_cast<char *>(static_cast<const char *>(pixels));
      XPutImage(s->display, static_cast<Window>(xwindow), static_cast<GC>(gc),
         ximg, 0, 0, 0, 0, static_cast<unsigned int>(w), static_cast<unsigned int>(h));
      ximg->data = nullptr;
      XDestroyImage(ximg);
      XFlush(s->display);
   }

   void window_base::impl::blit_cached_frame()
   {
      if (!ready || !visible || external_presentation) return;
      if (last_frame.size() > 0 && last_frame_width > 0 && last_frame_height > 0 && last_frame_stride > 0)
      {
         blit_pixels(last_frame.data(), last_frame_width, last_frame_height, last_frame_stride);
      }
   }

   window_base::window_base() = default;
   window_base::window_base(::pointer<impl> pimpl) : state(std::move(pimpl)) {}
   window_base::~window_base() = default;

   x11_window_handle window_base::handle() const { return state ? state->xwindow : 0; }
   bool window_base::configured() const { return state && state->configured; }

   void window_base::set_title(const ::string & title)
   {
      auto w = state;
      if (!w || !w->display || !w->xwindow) return;
      w->display->post([w, title] {
         if (!w->xwindow) return;
         auto s = w->display->state.get();
         XStoreName(s->display, static_cast<Window>(w->xwindow), title.c_str());
         XChangeProperty(s->display, static_cast<Window>(w->xwindow), s->atom_net_wm_name,
            s->atom_utf8_string, 8, PropModeReplace,
            reinterpret_cast<const unsigned char *>(title.c_str()), static_cast<int>(title.size()));
         XFlush(s->display);
      });
   }

   void window_base::set_geometry(int x, int y, int width, int height, bool move, bool resize)
   {
      auto w = state;
      if (!w || !w->display || !w->xwindow || (!move && !resize)) return;
      w->display->post([w, x, y, width, height, move, resize] {
         if (!w->xwindow) return;
         auto s = w->display->state.get();
         const int cw = std::max(1, width);
         const int ch = std::max(1, height);
         if (move && resize)
         {
            w->x = x;
            w->y = y;
            w->width = cw;
            w->height = ch;
            XMoveResizeWindow(s->display, static_cast<Window>(w->xwindow),
               x, y, static_cast<unsigned int>(cw), static_cast<unsigned int>(ch));
         }
         else if (move)
         {
            w->x = x;
            w->y = y;
            XMoveWindow(s->display, static_cast<Window>(w->xwindow), x, y);
         }
         else if (resize)
         {
            w->width = cw;
            w->height = ch;
            XResizeWindow(s->display, static_cast<Window>(w->xwindow),
               static_cast<unsigned int>(cw), static_cast<unsigned int>(ch));
         }
         XFlush(s->display);
      });
   }

   void window_base::resize(int width, int height)
   {
      set_geometry(0, 0, width, height, false, true);
   }

   void window_base::set_state(bool maximized, bool fullscreen, bool minimized)
   {
      auto w = state;
      if (!w || !w->display || !w->xwindow || w->is_popup) return;
      w->display->post([w, maximized, fullscreen, minimized] {
         if (!w->xwindow) return;
         auto s = w->display->state.get();
         auto xwin = static_cast<Window>(w->xwindow);
         if (w->maximized != maximized)
         {
            send_wm_state(s, xwin, maximized, s->atom_net_wm_state_maximized_vert, s->atom_net_wm_state_maximized_horz);
            w->maximized = maximized;
         }
         if (w->fullscreen != fullscreen)
         {
            send_wm_state(s, xwin, fullscreen, s->atom_net_wm_state_fullscreen);
            w->fullscreen = fullscreen;
         }
         if (minimized && !w->minimized)
         {
            XIconifyWindow(s->display, xwin, s->screen);
         }
         w->minimized = minimized;
         XFlush(s->display);
      });
   }

   void window_base::activate()
   {
      auto w = state;
      if (!w || !w->display || !w->xwindow) return;
      w->display->post([w] {
         if (!w->xwindow || !w->visible) return;
         auto s = w->display->state.get();
         auto xwin = static_cast<Window>(w->xwindow);
         XRaiseWindow(s->display, xwin);
         if (!w->is_popup)
         {
            XEvent ev = {};
            ev.xclient.type = ClientMessage;
            ev.xclient.window = xwin;
            ev.xclient.message_type = s->atom_net_active_window;
            ev.xclient.format = 32;
            ev.xclient.data.l[0] = 1;
            ev.xclient.data.l[1] = CurrentTime;
            XSendEvent(s->display, static_cast<Window>(s->root), False,
               SubstructureRedirectMask | SubstructureNotifyMask, &ev);
         }
         XFlush(s->display);
      });
   }

   void window_base::set_tool_window(bool tool)
   {
      auto w = state;
      if (!w || !w->display || !w->xwindow || w->is_popup) return;
      w->display->post([w, tool] {
         if (!w->xwindow) return;
         auto s = w->display->state.get();
         auto xwin = static_cast<Window>(w->xwindow);
         Atom wtype = tool ? s->atom_net_wm_window_type_utility : s->atom_net_wm_window_type_normal;
         XChangeProperty(s->display, xwin, s->atom_net_wm_window_type, XA_ATOM, 32,
            PropModeReplace, reinterpret_cast<const unsigned char *>(&wtype), 1);
         send_wm_state(s, xwin, tool, s->atom_net_wm_state_skip_taskbar, s->atom_net_wm_state_skip_pager);
         XFlush(s->display);
      });
   }

   void window_base::set_skip_taskbar(bool skip)
   {
      auto w = state;
      if (!w || !w->display || !w->xwindow || w->is_popup) return;
      w->display->post([w, skip] {
         if (!w->xwindow) return;
         auto s = w->display->state.get();
         auto xwin = static_cast<Window>(w->xwindow);
         send_wm_state(s, xwin, skip, s->atom_net_wm_state_skip_taskbar, s->atom_net_wm_state_skip_pager);
         XFlush(s->display);
      });
   }

   void window_base::set_owner(window_base * owner)
   {
      auto w = state;
      if (!w || !w->display || !w->xwindow) return;
      x11_window_handle owner_handle = owner ? owner->handle() : 0;
      w->display->post([w, owner_handle] {
         if (!w->xwindow) return;
         auto s = w->display->state.get();
         if (owner_handle)
            XSetTransientForHint(s->display, static_cast<Window>(w->xwindow), static_cast<Window>(owner_handle));
         else
            XDeleteProperty(s->display, static_cast<Window>(w->xwindow), XA_WM_TRANSIENT_FOR);
         XFlush(s->display);
      });
   }

   void window_base::hide()
   {
      auto w = state;
      if (!w || !w->display || !w->xwindow) return;
      w->display->send([w] {
         if (!w->xwindow || !w->visible) return;
         w->visible = false;
         auto s = w->display->state.get();
         XUnmapWindow(s->display, static_cast<Window>(w->xwindow));
         XFlush(s->display);
      });
   }

   void window_base::show()
   {
      auto w = state;
      if (!w || !w->display || !w->xwindow) return;
      w->display->send([w] {
         if (!w->xwindow || w->visible) return;
         w->visible = true;
         auto s = w->display->state.get();
         if (w->is_popup)
            XMapRaised(s->display, static_cast<Window>(w->xwindow));
         else
            XMapWindow(s->display, static_cast<Window>(w->xwindow));
         XFlush(s->display);
      });
   }

   void window_base::detach_events()
   {
      auto w = state;
      if (!w || !w->display) return;
      w->ready = false;
      w->display->send([w] {
         w->events = {};
         w->last_frame.clear();
         w->last_frame_width = 0;
         w->last_frame_height = 0;
         w->last_frame_stride = 0;
      });
   }

   void window_base::acquire_external_presentation()
   {
      auto w = state;
      if (!w || !w->display) return;
      w->display->send([w] {
         w->external_presentation = true;
      });
   }

   void window_base::release_external_presentation()
   {
      auto w = state;
      if (!w || !w->display) return;
      w->display->send([w] {
         w->external_presentation = false;
      });
   }

   bool window_base::present(const void * pixels, int width, int height, int stride)
   {
      auto w = state;
      if (!w || !w->display || !w->ready || w->external_presentation || !pixels || width <= 0 || height <= 0 || stride <= 0)
         return false;
      bool presented = false;
      w->display->send([w, pixels, width, height, stride, &presented] {
         if (!w->ready || !w->visible || w->external_presentation || !w->xwindow || !w->gc) return;
         if (w->is_popup && (w->width != width || w->height != height))
         {
            auto s = w->display->state.get();
            w->width = width;
            w->height = height;
            XResizeWindow(s->display, static_cast<Window>(w->xwindow),
               static_cast<unsigned int>(width), static_cast<unsigned int>(height));
         }
         const size_t total = static_cast<size_t>(stride) * static_cast<size_t>(height);
         w->last_frame.assign(pixels, total);
         w->last_frame_width = width;
         w->last_frame_height = height;
         w->last_frame_stride = stride;
         w->blit_pixels(pixels, width, height, stride);
         presented = true;
      });
      return presented;
   }

   void window_base::start_move()
   {
      auto w = state;
      if (!w || !w->display || !w->xwindow || w->is_popup) return;
      w->display->post([w] {
         if (!w->xwindow || !w->visible) return;
         auto s = w->display->state.get();
         Window root_ret = None, child_ret = None;
         int rx = 0, ry = 0, wx = 0, wy = 0;
         unsigned int mask = 0;
         if (!XQueryPointer(s->display, static_cast<Window>(s->root), &root_ret, &child_ret, &rx, &ry, &wx, &wy, &mask))
            return;
         XUngrabPointer(s->display, CurrentTime);
         XEvent ev = {};
         ev.xclient.type = ClientMessage;
         ev.xclient.window = static_cast<Window>(w->xwindow);
         ev.xclient.message_type = s->atom_net_wm_moveresize;
         ev.xclient.format = 32;
         ev.xclient.data.l[0] = rx;
         ev.xclient.data.l[1] = ry;
         ev.xclient.data.l[2] = 8; // _NET_WM_MOVERESIZE_MOVE
         ev.xclient.data.l[3] = Button1;
         ev.xclient.data.l[4] = 1;
         XSendEvent(s->display, static_cast<Window>(s->root), False,
            SubstructureRedirectMask | SubstructureNotifyMask, &ev);
         XFlush(s->display);
      });
   }

   void window_base::set_cursor(enum_cursor cursor)
   {
      unsigned int shape = XC_left_ptr;
      switch (cursor)
      {
      case e_cursor_hand: shape = XC_hand2; break;
      case e_cursor_text_select: shape = XC_xterm; break;
      case e_cursor_size_top_left: shape = XC_top_left_corner; break;
      case e_cursor_size_top: shape = XC_top_side; break;
      case e_cursor_size_top_right: shape = XC_top_right_corner; break;
      case e_cursor_size_right: shape = XC_right_side; break;
      case e_cursor_size_bottom_right: shape = XC_bottom_right_corner; break;
      case e_cursor_size_bottom: shape = XC_bottom_side; break;
      case e_cursor_size_bottom_left: shape = XC_bottom_left_corner; break;
      case e_cursor_size_left: shape = XC_left_side; break;
      case e_cursor_size_vertical: shape = XC_sb_v_double_arrow; break;
      case e_cursor_size_horizontal: shape = XC_sb_h_double_arrow; break;
      case e_cursor_move: shape = XC_fleur; break;
      case e_cursor_wait: shape = XC_watch; break;
      case e_cursor_wait_arrow: shape = XC_watch; break;
      default: break;
      }

      auto w = state;
      if (!w || !w->display)
         return;

      w->display->post([w, shape] {
         if (!w->xwindow || w->cursor_shape == shape)
            return;

         auto s = w->display->state.get();
         auto cursor = XCreateFontCursor(s->display, shape);
         if (!cursor)
            return;

         XDefineCursor(s->display, static_cast<Window>(w->xwindow), cursor);
         XFreeCursor(s->display, cursor);
         XFlush(s->display);
         w->cursor_shape = shape;
      });
   }

   void window_base::start_resize(uint32_t edges)
   {
      auto w = state;
      if (!w || !w->display || !w->xwindow || w->is_popup) return;
      const long direction = resize_direction_from_edges(edges);
      if (direction < 0) return;
      w->display->post([w, direction] {
         if (!w->xwindow || !w->visible) return;
         auto s = w->display->state.get();
         Window root_ret = None, child_ret = None;
         int rx = 0, ry = 0, wx = 0, wy = 0;
         unsigned int mask = 0;
         if (!XQueryPointer(s->display, static_cast<Window>(s->root), &root_ret, &child_ret, &rx, &ry, &wx, &wy, &mask))
            return;
         XUngrabPointer(s->display, CurrentTime);
         XEvent ev = {};
         ev.xclient.type = ClientMessage;
         ev.xclient.window = static_cast<Window>(w->xwindow);
         ev.xclient.message_type = s->atom_net_wm_moveresize;
         ev.xclient.format = 32;
         ev.xclient.data.l[0] = rx;
         ev.xclient.data.l[1] = ry;
         ev.xclient.data.l[2] = direction;
         ev.xclient.data.l[3] = Button1;
         ev.xclient.data.l[4] = 1;
         XSendEvent(s->display, static_cast<Window>(s->root), False,
            SubstructureRedirectMask | SubstructureNotifyMask, &ev);
         XFlush(s->display);
      });
   }

} // namespace acme_windowing_jammy_x11
