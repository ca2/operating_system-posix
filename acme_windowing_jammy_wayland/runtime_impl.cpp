//
// Created by camilo on 2026-12-19 16:37 <3ThomasBorregaardSørensen!! Mummi!! bilbo!!
//
//
// Created by camilo on 12/19/26.
//
#include "platform.h"
#include "runtime_impl.h"
#include <sys/poll.h>




namespace acme_windowing_jammy_wayland
{
    void runtime::impl::drain()
    {
        std::deque<std::function<void()>> pending;
        { std::lock_guard<std::mutex> lock(mutex); pending.swap(jobs); }
        for (auto & job : pending)
        {
            try { job(); }
            catch (const std::exception & error) { std::fprintf(stderr, "Wayland dispatch: %s\n", error.what()); }
            catch (...) { std::fprintf(stderr, "Wayland dispatch: application callback failed\n"); }
        }
    }


    void runtime::impl::loop()
    {
        while (running)
        {
            drain();
            while (wl_display_prepare_read(display) != 0)
                if (wl_display_dispatch_pending(display) < 0) { running = false; break; }
            if (!running) break;
            const int flushed = wl_display_flush(display);
            if (flushed < 0 && errno != EAGAIN) { wl_display_cancel_read(display); break; }
            pollfd fds[] = {{wl_display_get_fd(display), short(POLLIN | (flushed < 0 ? POLLOUT : 0)), 0}, {wake, POLLIN, 0}};
            int status;
            do { status = poll(fds, 2, 100); } while (status < 0 && errno == EINTR);
            if (status < 0 || (fds[0].revents & (POLLERR | POLLHUP | POLLNVAL)))
            { wl_display_cancel_read(display); break; }
            if (fds[0].revents & POLLIN)
            { if (wl_display_read_events(display) < 0) break; }
            else wl_display_cancel_read(display);
            if (fds[1].revents & POLLIN) { uint64_t value; (void)read(wake, &value, sizeof(value)); }
            if (wl_display_dispatch_pending(display) < 0) break;
        }
        running = false;
        drain();
    }
}  // namespace aacme_windowing_jammy_wayland




