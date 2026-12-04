#include <cstdlib>
#include <cstring>
#include <unistd.h>
#include <array>
#include <string>
#include <string_view>
#include <vector>
#include <sys/sysctl.h>
#include <sys/user.h>

void load_freebsd_x11_session_environment(const char *session_process)
{
   // Honor the caller's display, including SSH X11 forwarding and Wayland.
   const char *display = getenv("DISPLAY");
   if ((display && *display) || getenv("WAYLAND_DISPLAY") || getenv("WAYLAND_SOCKET") || issetugid())
      return;

   int process_mib[] = {CTL_KERN, KERN_PROC, KERN_PROC_UID, static_cast<int>(geteuid())};
   size_t process_bytes = 0;
   if (sysctl(process_mib, 4, nullptr, &process_bytes, nullptr, 0) != 0 || !process_bytes)
      return;

   std::vector<kinfo_proc> processes(process_bytes / sizeof(kinfo_proc) + 8);
   process_bytes = processes.size() * sizeof(kinfo_proc);
   if (sysctl(process_mib, 4, processes.data(), &process_bytes, nullptr, 0) != 0)
      return;
   processes.resize(process_bytes / sizeof(kinfo_proc));

   const long environment_limit = sysconf(_SC_ARG_MAX);
   if (environment_limit <= 0)
      return;
   std::vector<char> environment(static_cast<size_t>(environment_limit));
   constexpr std::array names{"DISPLAY", "XAUTHORITY", "DBUS_SESSION_BUS_ADDRESS",
                              "XDG_CURRENT_DESKTOP", "XDG_SESSION_TYPE"};
   std::array<std::string, names.size()> session;

   for (const auto &process : processes)
   {
      if (process.ki_ruid != getuid() || strcmp(process.ki_comm, session_process) != 0)
         continue;

      int environment_mib[] = {CTL_KERN, KERN_PROC, KERN_PROC_ENV, process.ki_pid};
      size_t bytes = environment.size();
      if (sysctl(environment_mib, 4, environment.data(), &bytes, nullptr, 0) != 0)
         continue;

      std::array<std::string, names.size()> candidate;
      for (size_t offset = 0; offset < bytes;)
      {
         const char *entry = environment.data() + offset;
         const auto *end = static_cast<const char *>(memchr(entry, '\0', bytes - offset));
         if (!end)
            break;
         std::string_view variable(entry, end - entry);
         const auto separator = variable.find('=');
         if (separator != std::string_view::npos)
         {
            for (size_t index = 0; index < names.size(); ++index)
            {
               if (variable.substr(0, separator) == names[index])
                  candidate[index] = variable.substr(separator + 1);
            }
         }
         offset = static_cast<size_t>(end - environment.data()) + 1;
      }

      if (candidate[4] != "x11" || !candidate[0].starts_with(':') ||
          !candidate[1].starts_with('/') || access(candidate[1].c_str(), R_OK) != 0)
         continue;
      if (!session[0].empty() && session != candidate)
         return; // The user has more than one matching session.
      session = candidate;
   }

   for (size_t index = 0; index < names.size(); ++index)
   {
      if (!session[index].empty())
         setenv(names[index], session[index].c_str(), index == 0);
   }
}
