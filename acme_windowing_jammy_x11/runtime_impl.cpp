#include "platform.h"
#include "runtime_impl.h"

#include <X11/Xlib.h>
#include <poll.h>
#include <unistd.h>
#include <cerrno>
#include <cstdio>
#include <stdexcept>


namespace acme_windowing_jammy_x11
{

   void runtime::impl::drain()
   {
      std::deque<::function<void()>> pending;
      {
         std::lock_guard<std::mutex> lock(mutex);
         pending.swap(jobs);
      }
      for (auto & job : pending)
      {
         try
         {
            if (job) job();
         }
         catch (const std::exception & error)
         {
            std::fprintf(stderr, "X11 dispatch: %s\n", error.what());
         }
         catch (...)
         {
            std::fprintf(stderr, "X11 dispatch: application callback failed\n");
         }
      }
   }

   void runtime::impl::loop()
   {
      const int xfd = ConnectionNumber(display);
      while (running)
      {
         drain();
         if (!running) break;

         while (XPending(display) > 0)
         {
            XEvent ev = {};
            XNextEvent(display, &ev);
            handle_event(&ev);
            if (!running) break;
         }

         XFlush(display);
         if (!running) break;
         if (XPending(display) > 0) continue;

         pollfd fds[] = {
            {xfd, POLLIN, 0},
            {wake, POLLIN, 0}
         };
         int status = 0;
         do
         {
            status = poll(fds, 2, 100);
         } while (status < 0 && errno == EINTR);

         if (status < 0 || (fds[0].revents & (POLLERR | POLLHUP | POLLNVAL)))
         {
            break;
         }
         if (fds[1].revents & POLLIN)
         {
            uint64_t value = 0;
            (void)read(wake, &value, sizeof(value));
         }
      }

      running = false;
      drain();
   }

} // namespace acme_windowing_jammy_x11
