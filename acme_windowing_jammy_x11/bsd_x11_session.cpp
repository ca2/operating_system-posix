#include <array>
#include <cstdlib>
#include <cstring>
#include <string>
#include <string_view>
#include <unistd.h>
#include <vector>
#include <sys/sysctl.h>
#ifdef __FreeBSD__
#include <sys/user.h>
#endif

namespace
{

   bool is_graphical_session_process(const char * comm)
   {
      return std::strcmp(comm, "plasmashell") == 0
         || std::strcmp(comm, "kwin_x11") == 0
         || std::strcmp(comm, "kwin_wayland") == 0
         || std::strcmp(comm, "kded6") == 0
         || std::strcmp(comm, "kded5") == 0
         || std::strcmp(comm, "gnome-shell") == 0
         || std::strcmp(comm, "xfce4-session") == 0
         || std::strcmp(comm, "mate-session") == 0
         || std::strcmp(comm, "cinnamon") == 0
         || std::strcmp(comm, "lxqt-session") == 0
         || std::strcmp(comm, "lxsession") == 0
         || std::strcmp(comm, "openbox") == 0
         || std::strcmp(comm, "fluxbox") == 0
         || std::strcmp(comm, "i3") == 0;
   }

   bool has_accessible_x11_session(const std::string & display, const std::string & xauthority)
   {
      if (display.empty() || display[0] != ':')
         return false;
      if (!xauthority.empty())
         return xauthority[0] == '/' && ::access(xauthority.c_str(), R_OK) == 0;
      const size_t dot = display.find('.', 1);
      const std::string display_number = display.substr(1, dot == std::string::npos ? std::string::npos : dot - 1);
      if (display_number.empty())
         return false;
      const std::string socket_path = "/tmp/.X11-unix/X" + display_number;
      return ::access(socket_path.c_str(), R_OK | W_OK) == 0;
   }

} // namespace

void discover_bsd_x11_session_environment()
{
#ifdef __FreeBSD__
   if (::issetugid())
      return;

   const char * cur_display = std::getenv("DISPLAY");
   const char * cur_xauth = std::getenv("XAUTHORITY");
   const bool has_display = cur_display && *cur_display;
   const bool has_xauth = cur_xauth && *cur_xauth;

   // Honor SSH X11 forwarding (non-local DISPLAY) or a session that already has DISPLAY + XAUTHORITY.
   if (has_display && (cur_display[0] != ':' || has_xauth))
      return;

   int process_mib[] = {CTL_KERN, KERN_PROC, KERN_PROC_UID, static_cast<int>(::geteuid())};
   size_t process_bytes = 0;
   if (::sysctl(process_mib, 4, nullptr, &process_bytes, nullptr, 0) != 0 || !process_bytes)
      return;

   std::vector<kinfo_proc> processes(process_bytes / sizeof(kinfo_proc) + 8);
   process_bytes = processes.size() * sizeof(kinfo_proc);
   if (::sysctl(process_mib, 4, processes.data(), &process_bytes, nullptr, 0) != 0)
      return;
   processes.resize(process_bytes / sizeof(kinfo_proc));

   const long env_limit = ::sysconf(_SC_ARG_MAX);
   if (env_limit <= 0)
      return;
   std::vector<char> env_buf(static_cast<size_t>(env_limit));

   constexpr std::array<const char *, 6> names = {
      "DISPLAY",
      "XAUTHORITY",
      "DBUS_SESSION_BUS_ADDRESS",
      "XDG_RUNTIME_DIR",
      "XDG_CURRENT_DESKTOP",
      "XDG_SESSION_TYPE"
   };
   constexpr size_t kDisplay = 0;
   constexpr size_t kXAuthority = 1;

   const auto display_base = [](std::string_view value) {
      const auto dot = value.find('.');
      return dot == std::string_view::npos ? value : value.substr(0, dot);
   };

   std::array<std::string, names.size()> session;
   bool have_session = false;
   bool from_primary_shell = false;

   for (const auto & proc : processes)
   {
      if (proc.ki_ruid != ::getuid() || !is_graphical_session_process(proc.ki_comm))
         continue;

      const bool is_primary = std::strcmp(proc.ki_comm, "plasmashell") == 0
         || std::strcmp(proc.ki_comm, "gnome-shell") == 0
         || std::strcmp(proc.ki_comm, "xfce4-session") == 0;
      if (from_primary_shell && !is_primary)
         continue;

      int env_mib[] = {CTL_KERN, KERN_PROC, KERN_PROC_ENV, proc.ki_pid};
      size_t bytes = env_buf.size();
      if (::sysctl(env_mib, 4, env_buf.data(), &bytes, nullptr, 0) != 0)
         continue;

      std::array<std::string, names.size()> candidate;
      for (size_t offset = 0; offset < bytes;)
      {
         const char * entry = env_buf.data() + offset;
         const auto * end = static_cast<const char *>(std::memchr(entry, '\0', bytes - offset));
         if (!end)
            break;
         std::string_view var(entry, static_cast<size_t>(end - entry));
         const auto sep = var.find('=');
         if (sep != std::string_view::npos)
         {
            const auto key = var.substr(0, sep);
            for (size_t i = 0; i < names.size(); ++i)
            {
               if (key == names[i])
                  candidate[i] = std::string(var.substr(sep + 1));
            }
         }
         offset = static_cast<size_t>(end - env_buf.data()) + 1;
      }

      if (candidate[kXAuthority].empty())
      {
         const char * home = std::getenv("HOME");
         if (home && home[0] == '/')
         {
            std::string home_xauth = std::string(home) + "/.Xauthority";
            if (::access(home_xauth.c_str(), R_OK) == 0)
               candidate[kXAuthority] = std::move(home_xauth);
         }
      }

      if (!has_accessible_x11_session(candidate[kDisplay], candidate[kXAuthority]))
         continue;

      if (has_display && display_base(candidate[kDisplay]) != display_base(cur_display))
         continue;

      if (have_session && !from_primary_shell && is_primary)
      {
         session = candidate;
         from_primary_shell = true;
         continue;
      }

      if (have_session)
      {
         if (display_base(session[kDisplay]) != display_base(candidate[kDisplay]))
            return; // Ambiguous: multiple distinct active graphical sessions.
         continue;
      }

      session = candidate;
      have_session = true;
      from_primary_shell = is_primary;
   }

   if (!have_session)
      return;

   for (size_t i = 0; i < names.size(); ++i)
   {
      if (!session[i].empty())
      {
         const char * existing = std::getenv(names[i]);
         if (!existing || !*existing)
            ::setenv(names[i], session[i].c_str(), 1);
      }
   }
#endif
}
