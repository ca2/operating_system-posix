#include <array>
#include <cstdlib>
#include <cstring>
#include <string>
#include <string_view>
#include <unistd.h>
#include <vector>
#include <sys/sysctl.h>
#include <sys/user.h>

namespace
{

   bool is_kde_session_process(const char *comm)
   {
      return strcmp(comm, "plasmashell") == 0
         || strcmp(comm, "kwin_wayland") == 0
         || strcmp(comm, "kwin_x11") == 0
         || strcmp(comm, "kded6") == 0
         || strcmp(comm, "kded5") == 0;
   }

   bool has_accessible_wayland_socket(const std::string &wayland_display, const std::string &runtime_dir)
   {
      if (wayland_display.empty())
         return false;
      if (wayland_display.starts_with('/'))
         return access(wayland_display.c_str(), R_OK | W_OK) == 0;
      if (!runtime_dir.starts_with('/'))
         return false;
      const std::string socket_path = runtime_dir + "/" + wayland_display;
      return access(socket_path.c_str(), R_OK | W_OK) == 0;
   }

   bool has_accessible_x11_session(const std::string &display, const std::string &xauthority)
   {
      if (!display.starts_with(':'))
         return false;
      if (!xauthority.empty())
         return xauthority.starts_with('/') && access(xauthority.c_str(), R_OK) == 0;
      // Extract display number from ":0" or ":0.0"
      const size_t dot = display.find('.', 1);
      const std::string display_number = display.substr(1, dot == std::string::npos ? std::string::npos : dot - 1);
      if (display_number.empty())
         return false;
      const std::string socket_path = "/tmp/.X11-unix/X" + display_number;
      return access(socket_path.c_str(), R_OK | W_OK) == 0;
   }

} // namespace

void load_freebsd_kde_session_environment()
{
   // Honor the caller's display, including SSH X11 forwarding and explicit Wayland/X11 env.
   if (getenv("DISPLAY") || getenv("WAYLAND_DISPLAY") || getenv("WAYLAND_SOCKET") || issetugid())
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

   constexpr std::array names{
      "DISPLAY",
      "XAUTHORITY",
      "WAYLAND_DISPLAY",
      "XDG_RUNTIME_DIR",
      "DBUS_SESSION_BUS_ADDRESS",
      "XDG_CURRENT_DESKTOP",
      "XDG_SESSION_TYPE",
      "QT_QPA_PLATFORM"
   };
   constexpr size_t kDisplay = 0;
   constexpr size_t kXAuthority = 1;
   constexpr size_t kWaylandDisplay = 2;
   constexpr size_t kXdgRuntimeDir = 3;

   std::array<std::string, names.size()> session;
   bool have_session = false;
   bool session_from_plasmashell = false;

   for (const auto &process : processes)
   {
      if (process.ki_ruid != getuid() || !is_kde_session_process(process.ki_comm))
         continue;

      const bool is_plasmashell = (strcmp(process.ki_comm, "plasmashell") == 0);
      if (session_from_plasmashell && !is_plasmashell)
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

      const bool valid_wayland = has_accessible_wayland_socket(candidate[kWaylandDisplay], candidate[kXdgRuntimeDir]);
      const bool valid_x11 = has_accessible_x11_session(candidate[kDisplay], candidate[kXAuthority]);
      if (!valid_wayland && !valid_x11)
         continue;

      if (have_session && !session_from_plasmashell && is_plasmashell)
      {
         session = candidate;
         session_from_plasmashell = true;
         continue;
      }

      if (have_session)
      {
         const bool same_display =
            (session[kDisplay] == candidate[kDisplay])
            && (session[kWaylandDisplay] == candidate[kWaylandDisplay])
            && (session[kXdgRuntimeDir] == candidate[kXdgRuntimeDir]);
         if (!same_display)
            return; // Ambiguous: user has multiple active graphical sessions.
         continue;
      }

      session = candidate;
      have_session = true;
      session_from_plasmashell = is_plasmashell;
   }

   if (!have_session)
      return;

   for (size_t index = 0; index < names.size(); ++index)
   {
      if (!session[index].empty())
         setenv(names[index], session[index].c_str(), 0);
   }
}
