//
// Created by camilo on 10/6/23 <3ThomasBorregaardSorensen!!
//
#include "platform.h"
//#include "display_base.h"
#include "runtime.h"
#include "runtime_impl.h"
#include "window_base.h"
#include "window_base_impl.h"
#include "acme/constant/user_message.h"
#include "acme/graphics/image/pixmap.h"
//#include "windowing_system_wayland/xfree86_key.h"
#include "acme/platform/system.h"
#include "acme/prototype/geometry2d/_text_stream.h"
#include "acme/constant/_user_key_text.h"
#include <xkbcommon/xkbcommon.h>

#include <unistd.h>
#include <thread>

#include <sys/mman.h>

bool is_control_character(ansi_character ansich)
{

   return ansich >= 0 && ansich <= 31;

}


bool is_control_character(const ::scoped_string & scopedstr)
{

   return scopedstr.length_in_bytes() == 1 && ::is_control_character(scopedstr.begin()[0]);

}

namespace acme_windowing_jammy_wayland
{



    window_base::window_base()
    {}



   window_base::window_base(::pointer<impl> value) : state(::transfer(value)) {}
   window_base::~window_base()
   {
      auto w = state.get();
      auto cleanup = [&] {
         auto s = w->owner->state.get(); w->events = {};
         if (s->pointer_window == w) s->pointer_window = nullptr;
         if (s->keyboard_window == w) s->keyboard_window = nullptr;
         s->windows.erase(w->surface); w->buffers.clear();
         xdg_toplevel_destroy(w->toplevel); xdg_surface_destroy(w->shell); wl_surface_destroy(w->surface);
      };
      try { w->owner->send(cleanup); }
      catch (...)
      {
         auto & thread = w->owner->state->thread;
         if (thread.joinable() && thread.get_id() != std::this_thread::get_id()) thread.join();
         cleanup();
      }
   }
   wl_surface * window_base::surface() const { return state->surface; }
   bool window_base::configured() const { return state->ready; }
   void window_base::acquire_external_presentation() { std::lock_guard<std::mutex> lock(state->presentation_mutex); ++state->external_presenters; }
   void window_base::release_external_presentation() { std::lock_guard<std::mutex> lock(state->presentation_mutex); if (state->external_presenters) --state->external_presenters; }
   void window_base::detach_events() { state->owner->send([&] { state->events = {}; }); }
   void window_base::set_title(const ::string & title)
    {

        state->owner->send([&] { xdg_toplevel_set_title(state->toplevel, title.c_str()); });
    }
   void window_base::resize(int width, int height) { state->owner->send([&] { state->width = std::max(1, width); state->height = std::max(1, height); }); }
   void window_base::set_state(bool maximized, bool fullscreen, bool minimized)
   {
      state->owner->send([&] {
         if (maximized) xdg_toplevel_set_maximized(state->toplevel); else xdg_toplevel_unset_maximized(state->toplevel);
         if (fullscreen) xdg_toplevel_set_fullscreen(state->toplevel, nullptr); else xdg_toplevel_unset_fullscreen(state->toplevel);
         if (minimized) xdg_toplevel_set_minimized(state->toplevel);
         wl_surface_commit(state->surface);
      });
   }
   void window_base::hide() { state->owner->send([&] { wl_surface_attach(state->surface, nullptr, 0, 0); wl_surface_commit(state->surface); state->visible = false; state->ready = false; state->hidden = true; }); }
   void window_base::show()
   {
      state->owner->send([&] {
         if (!state->hidden) return;
         state->hidden = false;
         // An unmapped xdg surface needs a fresh bufferless configure handshake.
         wl_surface_commit(state->surface);
         if (wl_display_roundtrip(state->owner->state->display) < 0)
            throw std::runtime_error("Wayland remap configure failed");
      });
   }
   static void buffer_release(void * data, wl_buffer *) { static_cast<shm_buffer *>(data)->busy = false; }
   static const wl_buffer_listener buffer_listener = {buffer_release};
   bool window_base::present(const void * pixels, int width, int height, int stride)
   {
      if (!pixels || width <= 0 || height <= 0 || width > 32768 || height > 32768 || stride < width * 4 || size_t(width) * height * 4 > INT32_MAX) throw std::invalid_argument("Invalid Wayland image layout");
      bool presented = false;
      state->owner->send([&] {
         auto w = state.get();
         std::lock_guard<std::mutex> presentation(w->presentation_mutex);
         if (!w->ready || w->external_presenters) return;
         shm_buffer * buffer = nullptr;
         for (auto & b : w->buffers) if (!b->busy && b->width == width && b->height == height) { buffer = b.get(); break; }
         if (!buffer)
         {
            w->buffers.predicate_erase( [](const auto b) { return !b->busy; });
            if (w->buffers.size() >= 3) return;
            auto b = create_newø<shm_buffer>();
             b->width = width; b->height = height; b->stride = width * 4; b->bytes = size_t(b->stride) * height;
            int fd = memfd_create("ca2-wayland-buffer", MFD_CLOEXEC);
            if (fd < 0) throw std::runtime_error("Cannot create Wayland shared memory");
            if (ftruncate(fd, b->bytes) < 0) { close(fd); throw std::runtime_error("Cannot size Wayland shared memory"); }
            b->m_pData = mmap(nullptr, b->bytes, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
            if (b->m_pData == MAP_FAILED) { close(fd); throw std::runtime_error("Cannot map Wayland shared memory"); }
            auto pool = wl_shm_create_pool(w->owner->state->shm, fd, b->bytes); close(fd);
            b->m_pwlbuffer = wl_shm_pool_create_buffer(pool, 0, width, height, b->stride, WL_SHM_FORMAT_ARGB8888); wl_shm_pool_destroy(pool);
            wl_buffer_add_listener(b->m_pwlbuffer, &buffer_listener, b.get()); buffer = b.get(); w->buffers.add(b);
         }
         for (int y = 0; y < height; ++y) memcpy(static_cast<char *>(buffer->m_pData) + y * buffer->stride, static_cast<const char *>(pixels) + y * stride, width * 4);
         buffer->busy = true; wl_surface_attach(w->surface, buffer->m_pwlbuffer, 0, 0); wl_surface_damage(w->surface, 0, 0, width, height); wl_surface_commit(w->surface); w->visible = true; presented = true;
      });
      return presented;
   }
   void window_base::start_move() { state->owner->send([&] { auto s = state->owner->state.get(); if (s->seat && s->serial) xdg_toplevel_move(state->toplevel, s->seat, s->serial); }); }
   void window_base::start_resize(uint32_t edges) { state->owner->send([&] { auto s = state->owner->state.get(); if (s->seat && s->serial) xdg_toplevel_resize(state->toplevel, s->seat, s->serial, edges); }); }





} // namespace acme_windowing_jammy_wayland



