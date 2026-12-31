#include "platform.h"
#include "process_control.h"
#include <cerrno>
#include <csignal>
#include <sys/wait.h>


namespace accessibility_posix::process_control
{


   ::e_status send_signal(::process_identifier processidentifier, int iSignal)
   {

      if (processidentifier <= 0)
      {

         return error_invalid_parameter;

      }

      if (::kill((pid_t) processidentifier, iSignal) == 0)
      {

         return success;

      }

      if (errno == ESRCH)
      {

         return success;

      }

      if (errno == EPERM)
      {

         return error_operation_not_permitted;

      }

      return error_failed;

   }


   ::e_status wait_for_exit(
      ::process_identifier processidentifier, const class ::time & timeTimeout)
   {

      if (processidentifier <= 0)
      {

         return error_invalid_parameter;

      }

      auto timeStart = ::time::now();

      for (;;)
      {

         // If the target is a direct child of the current process (e.g. an app
         // previously launched by store), reap it so it does not stay a zombie
         // for which kill(pid, 0) keeps returning 0.
         pid_t reaped = ::waitpid((pid_t) processidentifier, nullptr, WNOHANG);

         if (reaped == (pid_t) processidentifier)
         {

            return success;

         }

         if (::kill((pid_t) processidentifier, 0) != 0)
         {

            if (errno == ESRCH)
            {

               return success;

            }

            if (errno != EPERM)
            {

               return error_failed;

            }

         }

         auto timeElapsed = timeStart.elapsed();

         if (timeElapsed >= timeTimeout)
         {

            return error_timeout;

         }

         auto timeRemaining = timeTimeout - timeElapsed;

         preempt(timeRemaining < 100_ms ? timeRemaining : 100_ms);

      }

   }


} // namespace accessibility_posix::process_control
