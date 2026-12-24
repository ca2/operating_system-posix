#include "platform.h"
#include "runtime.h"
using const_char_pointer = const char *;
#include "runtime_impl.h"
#include "../wayland_static/wayland-xdg_wm_base.h"
#include <wayland-client.h>
#include <wayland-cursor.h>
#include <cstdio>
#include <sys/eventfd.h>
#include <sys/mman.h>
#include <unistd.h>
#include <linux/input-event-codes.h>
#include <algorithm>
#include <atomic>
#include <cerrno>
#include <cstring>
#include <future>
#include <mutex>
#include <stdexcept>


namespace acme_windowing_jammy_wayland
{


//    struct output_state : virtual public ::particle { runtime::impl * owner; wl_output * handle; output value; };
//    struct runtime::impl :
// virtual public particle
//    {
//       ~impl();
//       runtime * owner;
//       wl_display * display = nullptr;
//       wl_registry * registry = nullptr;
//       wl_compositor * compositor = nullptr;
//       wl_shm * shm = nullptr;
//       xdg_wm_base * shell = nullptr;
//       wl_seat * seat = nullptr;
//       wl_pointer * pointer = nullptr;
//       wl_keyboard * keyboard = nullptr;
//       wl_cursor_theme * cursor_theme = nullptr;
//       wl_surface * cursor_surface = nullptr;
//       xkb_context * xkb = nullptr;
//       xkb_keymap * keymap = nullptr;
//       xkb_state * keyboard_state = nullptr;
//       window_base::impl * pointer_window = nullptr;
//       window_base::impl * keyboard_window = nullptr;
//       ::map<uint32_t, uint32_t> pressed_keys;
//       double pointer_x = 0, pointer_y = 0;
//       uint32_t serial = 0;
//       ::map<uint32_t, ::pointer<output_state>> outputs;
//       std::thread thread;
//       std::atomic<bool> running{true};
//       int wake = -1;
//       std::mutex mutex;
//       std::deque<std::function<void()>> jobs;
//       ::map<wl_surface *, window_base::impl *> windows;
//       void drain()
//       {
//          std::deque<std::function<void()>> pending;
//          { std::lock_guard<std::mutex> lock(mutex); pending.swap(jobs); }
//          for (auto & job : pending)
//          {
//             try { job(); }
//             catch (const std::exception & error) { std::fprintf(stderr, "Wayland dispatch: %s\n", error.what()); }
//             catch (...) { std::fprintf(stderr, "Wayland dispatch: application callback failed\n"); }
//          }
//       }
//       void loop()
//       {
//          while (running)
//          {
//             drain();
//             while (wl_display_prepare_read(display) != 0)
//                if (wl_display_dispatch_pending(display) < 0) { running = false; break; }
//             if (!running) break;
//             const int flushed = wl_display_flush(display);
//             if (flushed < 0 && errno != EAGAIN) { wl_display_cancel_read(display); break; }
//             pollfd fds[] = {{wl_display_get_fd(display), short(POLLIN | (flushed < 0 ? POLLOUT : 0)), 0}, {wake, POLLIN, 0}};
//             int status;
//             do { status = poll(fds, 2, 100); } while (status < 0 && errno == EINTR);
//             if (status < 0 || (fds[0].revents & (POLLERR | POLLHUP | POLLNVAL)))
//             { wl_display_cancel_read(display); break; }
//             if (fds[0].revents & POLLIN)
//             { if (wl_display_read_events(display) < 0) break; }
//             else wl_display_cancel_read(display);
//             if (fds[1].revents & POLLIN) { uint64_t value; (void)read(wake, &value, sizeof(value)); }
//             if (wl_display_dispatch_pending(display) < 0) break;
//          }
//          running = false;
//          drain();
//       }
//    };

   static void output_geometry(void * data, wl_output *, int32_t x, int32_t y, int32_t, int32_t, int32_t, const char *, const char *, int32_t)
   { auto & o = static_cast<output_state *>(data)->value; o.bounds.x = x; o.bounds.y = y; }
   static void output_mode(void * data, wl_output *, uint32_t flags, int32_t width, int32_t height, int32_t)
   { if (flags & WL_OUTPUT_MODE_CURRENT) { auto & o = static_cast<output_state *>(data)->value; o.bounds.width = width; o.bounds.height = height; } }
   static void output_done(void *, wl_output *) {}
   static void output_scale(void * data, wl_output *, int32_t scale) { static_cast<output_state *>(data)->value.scale = std::max(1, scale); }
   static void output_name(void * data, wl_output *, const char * name) { static_cast<output_state *>(data)->value.name = name; }
   static void output_description(void *, wl_output *, const char *) {}
   static const wl_output_listener output_listener = {output_geometry, output_mode, output_done, output_scale, output_name, output_description};
   static window_base::impl * find_window(runtime::impl * s, wl_surface * surface)
   { const auto found = s->windows.find(surface); return found == s->windows.end() ? nullptr : found->m_element2; }
   template<class Function, class... Args> static void notify(Function & function, Args &&... args)
   {
      if (!function) return;
      try { function(std::forward<Args>(args)...); }
      catch (...) { std::fprintf(stderr, "Wayland event: application callback failed\n"); }
   }
   void runtime::impl::set_pointer_cursor(const char * name)
   {
      if (!pointer || !cursor_theme || !cursor_surface)
         return;

      auto cursor = wl_cursor_theme_get_cursor(cursor_theme, name);
      if (!cursor || !cursor->image_count)
         cursor = wl_cursor_theme_get_cursor(cursor_theme, "left_ptr");
      if (!cursor || !cursor->image_count || cursor == applied_cursor)
         return;

      auto image = cursor->images[0];
      auto buffer = wl_cursor_image_get_buffer(image);
      if (!buffer)
         return;

      wl_pointer_set_cursor(pointer, pointer_enter_serial, cursor_surface, image->hotspot_x, image->hotspot_y);
      wl_surface_attach(cursor_surface, buffer, 0, 0);
      wl_surface_damage(cursor_surface, 0, 0, image->width, image->height);
      wl_surface_commit(cursor_surface);
      applied_cursor = cursor;
   }

   static void pointer_enter(void * data, wl_pointer *, uint32_t serial, wl_surface * surface, wl_fixed_t x, wl_fixed_t y)
   {
      auto s = static_cast<runtime::impl *>(data);
      s->serial = serial;
      s->pointer_enter_serial = serial;
      s->pointer_window = find_window(s, surface);
      s->pointer_x = wl_fixed_to_double(x);
      s->pointer_y = wl_fixed_to_double(y);
      s->applied_cursor = nullptr;
      s->set_pointer_cursor("left_ptr");
      if (auto w = s->pointer_window)
         notify(w->events.motion, s->pointer_x, s->pointer_y);
   }
   static void pointer_leave(void * data, wl_pointer *, uint32_t, wl_surface *) { static_cast<runtime::impl *>(data)->pointer_window = nullptr; }
   static void pointer_motion(void * data, wl_pointer *, uint32_t, wl_fixed_t x, wl_fixed_t y)
   { auto s = static_cast<runtime::impl *>(data); s->pointer_x = wl_fixed_to_double(x); s->pointer_y = wl_fixed_to_double(y); auto w = s->pointer_window; if (w) notify(w->events.motion, s->pointer_x, s->pointer_y); }
   static void pointer_button(void * data, wl_pointer *, uint32_t serial, uint32_t, uint32_t button, uint32_t state)
   {
      auto s = static_cast<runtime::impl *>(data);
      s->serial = serial;
      if (auto w = s->pointer_window)
      {
         const bool pressed = state == WL_POINTER_BUTTON_STATE_PRESSED;
         if (pressed)
         {
            s->button_press_serial = serial;
            s->clipboard_selection.input_serial = serial;
         }
         notify(w->events.button, button, pressed, s->pointer_x, s->pointer_y);
      }
   }
   static void pointer_axis(void * data, wl_pointer *, uint32_t, uint32_t axis, wl_fixed_t value)
   { auto s = static_cast<runtime::impl *>(data); auto w = s->pointer_window; if (axis == WL_POINTER_AXIS_VERTICAL_SCROLL && w) notify(w->events.scroll, wl_fixed_to_double(value), s->pointer_x, s->pointer_y); }
   static void pointer_frame(void *, wl_pointer *) {}
   static void pointer_axis_source(void *, wl_pointer *, uint32_t) {}
   static void pointer_axis_stop(void *, wl_pointer *, uint32_t, uint32_t) {}
   static void pointer_axis_discrete(void *, wl_pointer *, uint32_t, int32_t) {}
   static const wl_pointer_listener pointer_listener = {pointer_enter, pointer_leave, pointer_motion, pointer_button, pointer_axis, pointer_frame, pointer_axis_source, pointer_axis_stop, pointer_axis_discrete};
   static void release_keyboard_keys(runtime::impl * s)
   {
      if (s->keyboard_window)
         for (const auto & key : s->pressed_keys)
            notify(s->keyboard_window->events.key, key.m_element1, key.m_element2, false, ::string{}, false);
      s->pressed_keys.clear();
   }
   static void restore_keyboard_keys(runtime::impl * s, const wl_array * keys)
   {
      if (!s->keyboard_window || !s->keyboard_state || !keys) return;
      const auto codes = static_cast<const uint32_t *>(keys->data);
      for (size_t i = 0; i < keys->size / sizeof(uint32_t); ++i)
      {
         const uint32_t code = codes[i];
         const auto symbol = xkb_state_key_get_one_sym(s->keyboard_state, code + 8);
         s->pressed_keys[code] = symbol;
         notify(s->keyboard_window->events.key, code, symbol, true, ::string{}, false);
      }
   }
   static void keyboard_keymap(void * data, wl_keyboard *, uint32_t format, int32_t fd, uint32_t size)
   {
      auto s = static_cast<runtime::impl *>(data);
      if (format != WL_KEYBOARD_KEYMAP_FORMAT_XKB_V1 || size == 0) { close(fd); return; }
      void * mapping = mmap(nullptr, size, PROT_READ, MAP_PRIVATE, fd, 0);
      close(fd);
      if (mapping == MAP_FAILED) return;
      auto map = xkb_keymap_new_from_string(s->xkb, static_cast<char *>(mapping), XKB_KEYMAP_FORMAT_TEXT_V1, XKB_KEYMAP_COMPILE_NO_FLAGS);
      munmap(mapping, size);
      if (!map) return;
      release_keyboard_keys(s);
      if (s->keyboard_state) xkb_state_unref(s->keyboard_state);
      if (s->keymap) xkb_keymap_unref(s->keymap);
      s->keymap = map; s->keyboard_state = xkb_state_new(map);
   }
   static void keyboard_enter(void * data, wl_keyboard *, uint32_t, wl_surface * surface, wl_array * keys)
   {
      auto s = static_cast<runtime::impl *>(data);
      release_keyboard_keys(s);
      s->keyboard_window = find_window(s, surface);
      if (s->keyboard_window) notify(s->keyboard_window->events.focus, true);
      restore_keyboard_keys(s, keys);
   }
   static void keyboard_leave(void * data, wl_keyboard *, uint32_t, wl_surface *)
   {
      auto s = static_cast<runtime::impl *>(data);
      if (s->keyboard_window)
      {
         // Releases may otherwise go to the newly focused application.
         release_keyboard_keys(s);
         notify(s->keyboard_window->events.focus, false);
      }
      s->clipboard_selection.input_serial = 0;
      s->pressed_keys.clear();
      s->keyboard_window = nullptr;
   }
   static void keyboard_key(void * data, wl_keyboard *, uint32_t serial, uint32_t, uint32_t key, uint32_t state)
   {
      auto s = static_cast<runtime::impl *>(data); s->serial = serial; auto w = s->keyboard_window;
      if (!w || !w->events.key || !s->keyboard_state) return;
      char text[128] = {};
      xkb_state_key_get_utf8(s->keyboard_state, key + 8, text, sizeof(text));
      const bool pressed = state == WL_KEYBOARD_KEY_STATE_PRESSED;
      if (pressed) s->clipboard_selection.input_serial = serial;
      auto symbol = xkb_state_key_get_one_sym(s->keyboard_state, key + 8);
      if (pressed) s->pressed_keys[key] = symbol;
      else if (auto it = s->pressed_keys.find(key); it != s->pressed_keys.end())
      { symbol = it->m_element2; s->pressed_keys.erase(it); }
      const char * shortcut_modifiers[] = {XKB_MOD_NAME_CTRL, XKB_MOD_NAME_ALT, XKB_MOD_NAME_LOGO};
      const bool shortcut = std::any_of(std::begin(shortcut_modifiers), std::end(shortcut_modifiers),
         [s](const char * modifier) {
            return xkb_state_mod_name_is_active(s->keyboard_state, modifier, XKB_STATE_MODS_EFFECTIVE) > 0;
         });
      const auto first_byte = static_cast<unsigned char>(text[0]);
      const bool control_character = (first_byte > 0 && first_byte < 0x20) || first_byte == 0x7f;
      notify(w->events.key, key, symbol, pressed, ::string(text), pressed && !shortcut && !control_character);
   }
   static void keyboard_modifiers(void * data, wl_keyboard *, uint32_t, uint32_t depressed, uint32_t latched, uint32_t locked, uint32_t group)
   { auto s = static_cast<runtime::impl *>(data); if (s->keyboard_state) xkb_state_update_mask(s->keyboard_state, depressed, latched, locked, 0, 0, group); }
   static void keyboard_repeat(void *, wl_keyboard *, int32_t, int32_t) {}
   static const wl_keyboard_listener keyboard_listener = {keyboard_keymap, keyboard_enter, keyboard_leave, keyboard_key, keyboard_modifiers, keyboard_repeat};
   static void seat_capabilities(void * data, wl_seat * seat, uint32_t capabilities)
   {
      auto s = static_cast<runtime::impl *>(data);
      if ((capabilities & WL_SEAT_CAPABILITY_POINTER) && !s->pointer) { s->pointer = wl_seat_get_pointer(seat); wl_pointer_add_listener(s->pointer, &pointer_listener, s); }
      if (!(capabilities & WL_SEAT_CAPABILITY_POINTER) && s->pointer) { wl_pointer_destroy(s->pointer); s->pointer = nullptr; s->pointer_window = nullptr; }
      if ((capabilities & WL_SEAT_CAPABILITY_KEYBOARD) && !s->keyboard) { s->keyboard = wl_seat_get_keyboard(seat); wl_keyboard_add_listener(s->keyboard, &keyboard_listener, s); }
      if (!(capabilities & WL_SEAT_CAPABILITY_KEYBOARD) && s->keyboard) { release_keyboard_keys(s); wl_keyboard_destroy(s->keyboard); s->keyboard = nullptr; s->keyboard_window = nullptr; }
   }
   static void seat_name(void *, wl_seat *, const char *) {}
   static const wl_seat_listener seat_listener = {seat_capabilities, seat_name};
   static void shell_ping(void *, xdg_wm_base * shell, uint32_t serial) { xdg_wm_base_pong(shell, serial); }
   static const xdg_wm_base_listener shell_listener = {shell_ping};
   static void registry_global(void * data, wl_registry * registry, uint32_t name, const char * interface, uint32_t version)
   {
      auto s = static_cast<runtime::impl *>(data);
      if (!strcmp(interface, wl_compositor_interface.name)) s->compositor = static_cast<wl_compositor *>(wl_registry_bind(registry, name, &wl_compositor_interface, std::min(version, 4u)));
      else if (!strcmp(interface, wl_shm_interface.name)) s->shm = static_cast<wl_shm *>(wl_registry_bind(registry, name, &wl_shm_interface, 1));
      else if (!strcmp(interface, xdg_wm_base_interface.name)) { s->shell = static_cast<xdg_wm_base *>(wl_registry_bind(registry, name, &xdg_wm_base_interface, std::min(version, 3u))); xdg_wm_base_add_listener(s->shell, &shell_listener, s); }
      else if (!strcmp(interface, wl_seat_interface.name) && !s->seat)
      {
         s->seat = static_cast<wl_seat *>(wl_registry_bind(registry, name, &wl_seat_interface, std::min(version, 5u)));
         wl_seat_add_listener(s->seat, &seat_listener, s);
         s->clipboard_selection.bind_seat(s->seat);
      }
      else if (!strcmp(interface, wl_data_device_manager_interface.name))
         s->clipboard_selection.bind_manager(registry, name);
      else if (!strcmp(interface, wl_output_interface.name))
      {

          auto psystem =      ::system();

          REFDBG_THIS(psystem);
         auto o = allocateø output_state();
          o->owner = s;
         o->handle = static_cast<wl_output *>(wl_registry_bind(registry, name, &wl_output_interface, std::min(version, 4u)));
         wl_output_add_listener(o->handle, &output_listener, o.get()); s->outputs[name] = ::transfer(o);
      }
   }
   static void registry_remove(void * data, wl_registry *, uint32_t name)
   { auto s = static_cast<runtime::impl *>(data); auto found = s->outputs.find(name); if (found != s->outputs.end()) { wl_output_destroy(found->m_element2->handle); s->outputs.erase(found); } }
   static const wl_registry_listener registry_listener = {registry_global, registry_remove};

   runtime::runtime() : state(allocateø impl())
   {
      auto s = state.get(); s->owner = this;
      s->display = wl_display_connect(nullptr);
      if (!s->display) throw std::runtime_error("Cannot connect to Wayland compositor");
      s->xkb = xkb_context_new(XKB_CONTEXT_NO_FLAGS);
      s->wake = eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC);
      s->registry = wl_display_get_registry(s->display);
      wl_registry_add_listener(s->registry, &registry_listener, s);
      if (wl_display_roundtrip(s->display) < 0 || wl_display_roundtrip(s->display) < 0 || !s->compositor || !s->shell || !s->shm || s->wake < 0 || !s->xkb)
         throw std::runtime_error("Wayland compositor lacks required XDG shell or shared memory support");
      s->cursor_theme = wl_cursor_theme_load(nullptr, 24, s->shm);
      s->cursor_surface = wl_compositor_create_surface(s->compositor);
      s->thread = std::thread([s] { s->loop(); });
   }
   runtime::~runtime() = default;
   runtime::impl::~impl()
   {
      auto s = this; s->running = false; uint64_t value = 1; (void)write(s->wake, &value, sizeof(value));
      if (s->thread.joinable()) s->thread.join();
      for (auto & o : s->outputs) wl_output_destroy(o.m_element2->handle);
      if (s->cursor_surface) wl_surface_destroy(s->cursor_surface);
      if (s->cursor_theme) wl_cursor_theme_destroy(s->cursor_theme);
      if (s->keyboard) wl_keyboard_destroy(s->keyboard);
      if (s->pointer) wl_pointer_destroy(s->pointer);
      s->clipboard_selection.clear();
      if (s->seat) wl_seat_destroy(s->seat);
      if (s->keyboard_state) xkb_state_unref(s->keyboard_state);
      if (s->keymap) xkb_keymap_unref(s->keymap);
      if (s->xkb) xkb_context_unref(s->xkb);
      if (s->shell) xdg_wm_base_destroy(s->shell);
      if (s->shm) wl_shm_destroy(s->shm);
      if (s->compositor) wl_compositor_destroy(s->compositor);
      if (s->registry) wl_registry_destroy(s->registry);
      if (s->display) wl_display_disconnect(s->display);
      if (s->wake >= 0) close(s->wake);
   }
   bool runtime::is_current() const { return state->thread.get_id() == std::this_thread::get_id(); }
   bool runtime::connected() const { return state->running; }
   wl_display * runtime::display() const { return state->display; }
   void runtime::post(::function<void()> job)
   {
      { std::lock_guard<std::mutex> lock(state->mutex); if (!state->running) throw std::runtime_error("Wayland display disconnected"); state->jobs.push_back(std::move(job)); }
      uint64_t value = 1; (void)write(state->wake, &value, sizeof(value));
   }
   void runtime::send(::function<void()> job)
   {
      if (is_current()) { job(); return; }
      auto task = std::make_shared<std::packaged_task<void()>>(std::move(job)); auto result = task->get_future();
      post([task] { (*task)(); }); result.get();
   }
   bool runtime::set_clipboard_text(const ::scoped_string & text)
   {
      bool stored = false;
      send([&] { stored = state->clipboard_selection.publish(text); });
      return stored;
   }

   bool runtime::get_clipboard_text(::string & text)
   {
      bool owned = false;
      int read_fd = -1;
      const bool on_dispatch_thread = is_current();
      send([&] {
         owned = state->clipboard_selection.read_owned_text(text);
         // The display thread must keep dispatching while the owner writes.
         if (!owned && !on_dispatch_thread) read_fd = state->clipboard_selection.request_text();
      });
      return owned || (read_fd >= 0 && clipboard::read_text(read_fd, text));
   }

   bool runtime::has_clipboard_text()
   {
      bool available = false;
      send([&] { available = state->clipboard_selection.has_text(); });
      return available;
   }
   bool runtime::get_clipboard_png(::memory & png)
   {
      if (is_current()) return false;
      int read_fd = -1;
      send([&] { read_fd = state->clipboard_selection.request_png(); });
      return read_fd >= 0 && clipboard::read_data(read_fd, png);
   }

   bool runtime::has_clipboard_png()
   {
      bool available = false;
      send([&] { available = state->clipboard_selection.has_png(); });
      return available;
   }

   bool runtime::has_clipboard_file_list()
   {
      bool available = false;
      send([&] { available = state->clipboard_selection.has_file_list(); });
      return available;
   }

   bool runtime::get_clipboard_file_list(::string & text, bool gnome)
   {
      bool owned = false;
      const bool on_dispatch_thread = is_current();
      int read_fd = -1;
      send([&] {
         owned = state->clipboard_selection.read_owned_file_list(text, gnome);
         if (!owned && !on_dispatch_thread) read_fd = state->clipboard_selection.request_file_list(gnome);
      });
      return owned || (read_fd >= 0 && clipboard::read_text(read_fd, text));
   }

   bool runtime::set_clipboard_file_list(const ::scoped_string & uris, const ::scoped_string & gnome)
   {
      bool stored = false;
      send([&] { stored = state->clipboard_selection.publish_files(uris, gnome); });
      return stored;
   }
   ::array<output> runtime::outputs()
   {
      ::array<output> result;
      send([&] { for (const auto & item : state->outputs)
      { auto o = item.m_element2->value; o.bounds.width /= o.scale; o.bounds.height /= o.scale; result.add(o); } });
      return result;
   }
   static void surface_configure(void * data, xdg_surface * shell, uint32_t serial)
   {
      auto w = static_cast<window_base::impl *>(data); xdg_surface_ack_configure(shell, serial);
      // A configure already queued before unmapping cannot make a hidden
      // surface ready for presentation again.
      w->ready = !w->hidden;
      if (w->hidden) return;
      notify(w->events.configure, w->width, w->height);
   }
   static const xdg_surface_listener surface_listener = {surface_configure};
   static void toplevel_configure(void * data, xdg_toplevel *, int32_t width, int32_t height, wl_array *)
   { auto w = static_cast<window_base::impl *>(data); if (width > 0) w->width = width; if (height > 0) w->height = height; }
   static void toplevel_close(void * data, xdg_toplevel *) { auto w = static_cast<window_base::impl *>(data); notify(w->events.close); }
   static const xdg_toplevel_listener toplevel_listener = {toplevel_configure, toplevel_close};
   static void popup_configure(void * data, xdg_popup *, int32_t, int32_t, int32_t width, int32_t height)
   { auto w = static_cast<window_base::impl *>(data); if (width > 0) w->width = width; if (height > 0) w->height = height; }
   static void popup_done(void * data, xdg_popup *)
   { auto w = static_cast<window_base::impl *>(data); notify(w->events.close); }
   static void popup_repositioned(void *, xdg_popup *, uint32_t) {}
   static const xdg_popup_listener popup_listener = {popup_configure, popup_done, popup_repositioned};


   ::pointer<window_base> runtime::create_window(int width, int height, const ::string & title, const ::string & appId, callbacks events)
   {
      ::pointer<window_base> result;
      send([&] {
         auto w = create_newø<window_base::impl>();
          w->owner = this; w->width = std::max(1, width); w->height = std::max(1, height); w->events = std::move(events);
         w->surface = wl_compositor_create_surface(state->compositor); w->shell = xdg_wm_base_get_xdg_surface(state->shell, w->surface);
         w->toplevel = xdg_surface_get_toplevel(w->shell);
         xdg_surface_add_listener(w->shell, &surface_listener, w.get()); xdg_toplevel_add_listener(w->toplevel, &toplevel_listener, w.get());
         xdg_toplevel_set_title(w->toplevel, title.c_str()); xdg_toplevel_set_app_id(w->toplevel, appId.c_str());
         state->windows[w->surface] = w.get();
         wl_surface_commit(w->surface);
         // Complete the initial XDG configure before higher-level create callbacks
         // can synchronously request a drawable surface on another thread.
         if (wl_display_roundtrip(state->display) < 0 || !w->ready)
            throw std::runtime_error("Wayland initial surface configure failed");
         result = allocateø window_base(::transfer(w));
      });
      return result;
   }

   ::pointer<window_base> runtime::create_popup(window_base * parent, int anchor_x, int anchor_y, int width, int height, callbacks events)
   {
      ::pointer<window_base> result;
      send([&] {
         if (!parent || !parent->state || !parent->state->shell)
            throw std::runtime_error("Wayland popup parent surface is missing");
         auto w = create_newø<window_base::impl>();
         w->owner = this;
         w->width = std::max(1, width);
         w->height = std::max(1, height);
         w->popup_width = w->width;
         w->popup_height = w->height;
         w->anchor_x = anchor_x;
         w->anchor_y = anchor_y;
         w->events = std::move(events);
         w->surface = wl_compositor_create_surface(state->compositor);
         w->shell = xdg_wm_base_get_xdg_surface(state->shell, w->surface);
         auto positioner = xdg_wm_base_create_positioner(state->shell);
         xdg_positioner_set_size(positioner, w->width, w->height);
         xdg_positioner_set_anchor_rect(positioner, anchor_x, anchor_y, 1, 1);
         xdg_positioner_set_anchor(positioner, XDG_POSITIONER_ANCHOR_BOTTOM_LEFT);
         xdg_positioner_set_gravity(positioner, XDG_POSITIONER_GRAVITY_BOTTOM_RIGHT);
         xdg_positioner_set_constraint_adjustment(positioner,
            XDG_POSITIONER_CONSTRAINT_ADJUSTMENT_SLIDE_X |
            XDG_POSITIONER_CONSTRAINT_ADJUSTMENT_SLIDE_Y |
            XDG_POSITIONER_CONSTRAINT_ADJUSTMENT_FLIP_X |
            XDG_POSITIONER_CONSTRAINT_ADJUSTMENT_FLIP_Y);
         w->popup = xdg_surface_get_popup(w->shell, parent->state->shell, positioner);
         xdg_positioner_destroy(positioner);
         xdg_surface_add_listener(w->shell, &surface_listener, w.get());
         xdg_popup_add_listener(w->popup, &popup_listener, w.get());
         state->windows[w->surface] = w.get();
         wl_surface_commit(w->surface);
         if (wl_display_roundtrip(state->display) < 0 || !w->ready)
            throw std::runtime_error("Wayland initial popup configure failed");
         result = allocateø window_base(::transfer(w));
      });
      return result;
   }

}
