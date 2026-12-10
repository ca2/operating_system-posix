#include <cstdlib>
#include <cstring>
#include <unistd.h>
#include <array>
#include <string>
#include <string_view>
#include <vector>
#include <sys/sysctl.h>
#ifdef __FreeBSD__
#include <sys/user.h>
#endif

void load_bsd_x11_session_environment(const char *session_process)
{
   // Honor Wayland and avoid reading another process's environment when setugid.
   if (getenv("WAYLAND_DISPLAY") || getenv("WAYLAND_SOCKET") || issetugid())
      return;

   const char *display = getenv("DISPLAY");
   const bool has_display = display && *display;
   const char *dbus_address = getenv("DBUS_SESSION_BUS_ADDRESS");
   const bool has_dbus = dbus_address && *dbus_address;

   // Honor SSH X11 forwarding or a session that already has both DISPLAY and D-Bus.
   if (has_display && (has_dbus || display[0] != ':'))
      return;

#ifdef __NetBSD__
   using proc_info = kinfo_proc2;
   int process_mib[] = {CTL_KERN, KERN_PROC2, KERN_PROC_UID, static_cast<int>(geteuid()), sizeof(proc_info), 0};
#elif defined(__OpenBSD__)
   using proc_info = kinfo_proc;
   int process_mib[] = {CTL_KERN, KERN_PROC, KERN_PROC_UID, static_cast<int>(geteuid()), sizeof(proc_info), 0};
#else
   using proc_info = kinfo_proc;
   int process_mib[] = {CTL_KERN, KERN_PROC, KERN_PROC_UID, static_cast<int>(geteuid())};
#endif
   constexpr auto process_mib_size = sizeof(process_mib) / sizeof(process_mib[0]);
   size_t process_bytes = 0;
   if (sysctl(process_mib, process_mib_size, nullptr, &process_bytes, nullptr, 0) != 0 || !process_bytes)
      return;

   std::vector<proc_info> processes(process_bytes / sizeof(proc_info) + 8);
   process_bytes = processes.size() * sizeof(proc_info);
#if defined(__OpenBSD__) || defined(__NetBSD__)
   process_mib[5] = static_cast<int>(processes.size());
#endif
   if (sysctl(process_mib, process_mib_size, processes.data(), &process_bytes, nullptr, 0) != 0)
      return;
   processes.resize(process_bytes / sizeof(proc_info));

   const long environment_limit = sysconf(_SC_ARG_MAX);
   if (environment_limit <= 0)
      return;
#ifdef __OpenBSD__
   // OpenBSD returns a pointer table followed by the strings.
   std::vector<char *> environment(static_cast<size_t>(environment_limit) / sizeof(char *) + 1);
#else
   std::vector<char> environment(static_cast<size_t>(environment_limit));
#endif
   constexpr std::array names{"DISPLAY", "XAUTHORITY", "DBUS_SESSION_BUS_ADDRESS",
                              "XDG_CURRENT_DESKTOP", "XDG_SESSION_TYPE"};
   std::array<std::string, names.size()> session;
   const auto display_base = [](std::string_view value)
   {
      const auto dot = value.find('.');
      return dot == std::string_view::npos ? value : value.substr(0, dot);
   };

   for (const auto &process : processes)
   {
#if defined(__OpenBSD__) || defined(__NetBSD__)
      if (process.p_ruid != getuid() || strcmp(process.p_comm, session_process) != 0)
         continue;
      int environment_mib[] = {CTL_KERN, KERN_PROC_ARGS, process.p_pid, KERN_PROC_ENV};
#else
      if (process.ki_ruid != getuid() || strcmp(process.ki_comm, session_process) != 0)
         continue;
      int environment_mib[] = {CTL_KERN, KERN_PROC, KERN_PROC_ENV, process.ki_pid};
#endif

      size_t bytes = environment.size() * sizeof(environment[0]);
      if (sysctl(environment_mib, 4, environment.data(), &bytes, nullptr, 0) != 0)
         continue;

      std::array<std::string, names.size()> candidate;
      const auto record_variable = [&](std::string_view variable)
      {
         const auto separator = variable.find('=');
         if (separator != std::string_view::npos)
         {
            for (size_t index = 0; index < names.size(); ++index)
            {
               if (variable.substr(0, separator) == names[index])
                  candidate[index] = variable.substr(separator + 1);
            }
         }
      };

#ifdef __OpenBSD__
      for (size_t index = 0; index < bytes / sizeof(environment[0]) && environment[index]; ++index)
         record_variable(environment[index]);
#else
      for (size_t offset = 0; offset < bytes;)
      {
         const char *entry = environment.data() + offset;
         const auto *end = static_cast<const char *>(memchr(entry, '\0', bytes - offset));
         if (!end)
            break;
         record_variable(std::string_view(entry, end - entry));
         offset = static_cast<size_t>(end - environment.data()) + 1;
      }
#endif

#if defined(__OpenBSD__) || defined(__NetBSD__)
      // Xfce started by xenodm or startx can omit these environment variables.
      if (candidate[4].empty())
         candidate[4] = "x11";
      if (candidate[1].empty())
      {
         const char *home = getenv("HOME");
         if (home && home[0] == '/')
            candidate[1] = std::string(home) + "/.Xauthority";
      }
#endif

      if (candidate[4] != "x11" || !candidate[0].starts_with(':') ||
          !candidate[1].starts_with('/') || access(candidate[1].c_str(), R_OK) != 0)
         continue;
      if (has_display && display_base(candidate[0]) != display_base(display))
         continue;
      if (!session[0].empty() && session != candidate)
         return; // The user has more than one matching session.
      session = candidate;
   }

   for (size_t index = 0; index < names.size(); ++index)
   {
      if (!session[index].empty())
      {
         const char *existing = getenv(names[index]);
         if (!existing || !*existing)
            setenv(names[index], session[index].c_str(), 1);
      }
   }
}
