#include "acme/_start.h"
#include "aura/_.h"
#include "jammy_desktop_integration.h"
#include "acme/constant/windowing2.h"
#include "acme/windowing/_.h"
#include <gio/gio.h>
#include <glib.h>
#include <algorithm>
#include <cctype>
#include <string>
#include <vector>


namespace windowing_jammy
{


   namespace
   {


      std::string trim_copy(const std::string & value)
      {
         size_t start = 0;
         while (start < value.size() && std::isspace(static_cast<unsigned char>(value[start])))
            ++start;
         size_t end = value.size();
         while (end > start && std::isspace(static_cast<unsigned char>(value[end - 1])))
            --end;
         return value.substr(start, end - start);
      }


      std::string to_lower_copy(std::string value)
      {
         std::transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) {
            return static_cast<char>(std::tolower(ch));
         });
         return value;
      }


      bool icontains(const std::string & haystack, const std::string & needle)
      {
         if (needle.empty()) return true;
         return to_lower_copy(haystack).find(to_lower_copy(needle)) != std::string::npos;
      }


      bool run_command(const std::vector<std::string> & args, std::string * pstdout = nullptr)
      {
         if (args.empty()) return false;

         std::vector<char *> argv;
         argv.reserve(args.size() + 1);
         for (const auto & arg : args)
         {
            argv.push_back(const_cast<char *>(arg.c_str()));
         }
         argv.push_back(nullptr);

         gchar * standard_output = nullptr;
         gchar * standard_error = nullptr;
         gint exit_status = 0;
         GError * error = nullptr;

         gboolean spawned = g_spawn_sync(
            nullptr,
            argv.data(),
            nullptr,
            G_SPAWN_SEARCH_PATH,
            nullptr,
            nullptr,
            pstdout ? &standard_output : nullptr,
            &standard_error,
            &exit_status,
            &error);

         bool ok = false;
         if (spawned)
         {
            ok = g_spawn_check_wait_status(exit_status, &error) == TRUE;
            if (pstdout && standard_output)
            {
               *pstdout = standard_output;
            }
         }

         g_free(standard_output);
         g_free(standard_error);
         g_clear_error(&error);
         return ok;
      }


      std::string unquote_gsettings_string(const std::string & raw)
      {
         std::string s = trim_copy(raw);
         if (s.size() >= 2 && ((s.front() == '\'' && s.back() == '\'') || (s.front() == '"' && s.back() == '"')))
         {
            s = s.substr(1, s.size() - 2);
         }
         return s;
      }


      std::string strip_file_uri(const std::string & raw)
      {
         std::string s = trim_copy(raw);
         const std::string prefix = "file://";
         if (s.rfind(prefix, 0) == 0)
         {
            s.erase(0, prefix.size());
         }
         gchar * unescaped = g_uri_unescape_string(s.c_str(), nullptr);
         if (unescaped)
         {
            std::string decoded(unescaped);
            g_free(unescaped);
            return decoded;
         }
         return s;
      }


      std::string to_file_uri(const std::string & path)
      {
         if (path.rfind("file://", 0) == 0)
         {
            return path;
         }
         gchar * uri = g_filename_to_uri(path.c_str(), nullptr, nullptr);
         if (uri)
         {
            std::string result(uri);
            g_free(uri);
            return result;
         }
         return "file://" + path;
      }


      bool gsettings_get_string(const char * schema, const char * key, std::string & value)
      {
         std::string out;
         if (!run_command({"gsettings", "get", schema, key}, &out))
         {
            return false;
         }
         value = unquote_gsettings_string(out);
         return true;
      }


      bool gsettings_set_string(const char * schema, const char * key, const std::string & value)
      {
         return run_command({"gsettings", "set", schema, key, value});
      }


      bool xfconf_get_string(const char * channel, const char * property, std::string & value)
      {
         std::string out;
         if (!run_command({"xfconf-query", "-c", channel, "-p", property}, &out))
         {
            return false;
         }
         value = trim_copy(out);
         return !value.empty();
      }


      bool xfconf_set_string(const char * channel, const char * property, const std::string & value)
      {
         return run_command({
            "xfconf-query", "-c", channel, "-p", property,
            "--create", "-t", "string", "-s", value
         });
      }


      bool xfconf_set_int(const char * channel, const char * property, int value)
      {
         return run_command({
            "xfconf-query", "-c", channel, "-p", property,
            "--create", "-t", "int", "-s", std::to_string(value)
         });
      }


      bool xfconf_set_bool(const char * channel, const char * property, bool value)
      {
         return run_command({
            "xfconf-query", "-c", channel, "-p", property,
            "--create", "-t", "bool", "-s", value ? "true" : "false"
         });
      }


      std::vector<std::string> split_lines(const std::string & text)
      {
         std::vector<std::string> lines;
         size_t pos = 0;
         while (pos < text.size())
         {
            size_t nl = text.find('\n', pos);
            if (nl == std::string::npos) nl = text.size();
            std::string line = trim_copy(text.substr(pos, nl - pos));
            if (!line.empty())
            {
               lines.push_back(std::move(line));
            }
            pos = nl + 1;
         }
         return lines;
      }


      bool ends_with(const std::string & str, const std::string & suffix)
      {
         return str.size() >= suffix.size()
            && str.compare(str.size() - suffix.size(), suffix.size(), suffix) == 0;
      }


      bool begins_with(const std::string & str, const std::string & prefix)
      {
         return str.size() >= prefix.size()
            && str.compare(0, prefix.size(), prefix) == 0;
      }


      bool gtk3_theme_exists(const std::string & theme)
      {
         if (theme.empty()) return false;

         gchar * user_path = g_build_filename(g_get_user_data_dir(), "themes", theme.c_str(), "gtk-3.0", nullptr);
         bool found = g_file_test(user_path, G_FILE_TEST_IS_DIR) == TRUE;
         g_free(user_path);
         if (found) return true;

         gchar * home_path = g_build_filename(g_get_home_dir(), ".themes", theme.c_str(), "gtk-3.0", nullptr);
         found = g_file_test(home_path, G_FILE_TEST_IS_DIR) == TRUE;
         g_free(home_path);
         if (found) return true;

         const gchar * const * data_dirs = g_get_system_data_dirs();
         if (data_dirs)
         {
            for (const gchar * const * p = data_dirs; *p; ++p)
            {
               gchar * sys_path = g_build_filename(*p, "themes", theme.c_str(), "gtk-3.0", nullptr);
               found = g_file_test(sys_path, G_FILE_TEST_IS_DIR) == TRUE;
               g_free(sys_path);
               if (found) return true;
            }
         }

         return false;
      }


      bool ensure_ca2_adwaita_theme(bool bDarkMode, std::string & outThemeName)
      {
         outThemeName = bDarkMode ? "ca2-Adwaita-dark" : "ca2-Adwaita-light";
         gchar * directory = g_build_filename(g_get_user_data_dir(), "themes", outThemeName.c_str(), "gtk-3.0", nullptr);
         if (g_mkdir_with_parents(directory, 0700) != 0)
         {
            g_free(directory);
            return false;
         }

         const char * css = bDarkMode
            ? "@import url(\"resource:///org/gtk/libgtk/theme/Adwaita/gtk-contained-dark.css\");\n"
            : "@import url(\"resource:///org/gtk/libgtk/theme/Adwaita/gtk-contained.css\");\n";

         gchar * path_gtk = g_build_filename(directory, "gtk.css", nullptr);
         bool written = g_file_set_contents(path_gtk, css, -1, nullptr) == TRUE;
         g_free(path_gtk);

         gchar * path_dark = g_build_filename(directory, "gtk-dark.css", nullptr);
         written = (g_file_set_contents(path_dark, css, -1, nullptr) == TRUE) && written;
         g_free(path_dark);

         g_free(directory);
         return written;
      }


      std::string resolve_xfce_theme_for_dark_mode(bool bDarkMode, const std::string & preferredTheme)
      {
         std::string trimmedPreferred = trim_copy(preferredTheme);
         if (!trimmedPreferred.empty())
         {
            return trimmedPreferred;
         }

         std::string currentTheme;
         xfconf_get_string("xsettings", "/Net/ThemeName", currentTheme);

         if (!currentTheme.empty())
         {
            bool currentIsDark = icontains(currentTheme, "dark");

            // Keep an already-matching custom theme if it isn't our synthetic pair.
            if (currentIsDark == bDarkMode
               && currentTheme != "ca2-Adwaita-dark"
               && currentTheme != "ca2-Adwaita-light"
               && (currentTheme != "Adwaita" || !bDarkMode))
            {
               return currentTheme;
            }

            if (bDarkMode)
            {
               if (gtk3_theme_exists(currentTheme + "-dark")) return currentTheme + "-dark";
               if (gtk3_theme_exists(currentTheme + "-Dark")) return currentTheme + "-Dark";

               // Handle themes like Mint-Y-Blue -> Mint-Y-Dark-Blue
               if (begins_with(currentTheme, "Mint-Y-"))
               {
                  std::string candidate = "Mint-Y-Dark-" + currentTheme.substr(7);
                  if (gtk3_theme_exists(candidate)) return candidate;
               }
            }
            else
            {
               std::string stripped = currentTheme;
               if (ends_with(stripped, "-dark") || ends_with(stripped, "-Dark"))
               {
                  stripped.erase(stripped.size() - 5);
                  if (gtk3_theme_exists(stripped)) return stripped;
               }
               if (begins_with(currentTheme, "Mint-Y-Dark-"))
               {
                  std::string candidate = "Mint-Y-" + currentTheme.substr(12);
                  if (gtk3_theme_exists(candidate)) return candidate;
               }
               if (currentTheme == "Adwaita-dark")
               {
                  return "Adwaita";
               }
            }
         }

         std::string fallbackTheme;
         if (!ensure_ca2_adwaita_theme(bDarkMode, fallbackTheme))
         {
            throw ::exception(error_failed, "Could not create the XFCE appearance theme.");
         }
         return fallbackTheme;
      }


      bool query_portal_dark_mode(bool & bDarkOut)
      {
         GError * error = nullptr;
         GDBusConnection * conn = g_bus_get_sync(G_BUS_TYPE_SESSION, nullptr, &error);
         if (!conn)
         {
            g_clear_error(&error);
            return false;
         }

         GVariant * reply = g_dbus_connection_call_sync(
            conn,
            "org.freedesktop.portal.Desktop",
            "/org/freedesktop/portal/desktop",
            "org.freedesktop.portal.Settings",
            "Read",
            g_variant_new("(ss)", "org.freedesktop.appearance", "color-scheme"),
            G_VARIANT_TYPE("(v)"),
            G_DBUS_CALL_FLAGS_NONE,
            1000,
            nullptr,
            &error);

         g_object_unref(conn);

         if (!reply)
         {
            g_clear_error(&error);
            return false;
         }

         GVariant * outer = nullptr;
         g_variant_get(reply, "(v)", &outer);
         bool ok = false;
         if (outer)
         {
            GVariant * inner = outer;
            if (g_variant_is_of_type(outer, G_VARIANT_TYPE_VARIANT))
            {
               inner = g_variant_get_variant(outer);
            }
            if (inner && g_variant_is_of_type(inner, G_VARIANT_TYPE_UINT32))
            {
               guint32 scheme = g_variant_get_uint32(inner);
               // 1 = prefer dark, 2 = prefer light, 0 = no preference
               if (scheme == 1 || scheme == 2)
               {
                  bDarkOut = (scheme == 1);
                  ok = true;
               }
            }
            if (inner && inner != outer)
            {
               g_variant_unref(inner);
            }
            g_variant_unref(outer);
         }
         g_variant_unref(reply);
         return ok;
      }


      std::vector<std::string> discover_xfce_monitors(const ::string_array_base & straOutputNames)
      {
         std::vector<std::string> monitors;
         for (::collection::index i = 0; i < straOutputNames.get_count(); ++i)
         {
            std::string name = trim_copy(straOutputNames[i].c_str());
            if (!name.empty() && name != "default")
            {
               monitors.push_back(name);
            }
         }
         if (!monitors.empty())
         {
            return monitors;
         }

         // Fallback 1: xfconf displays channel (/Default/<OutputName>)
         std::string displaysOut;
         if (run_command({"xfconf-query", "-c", "displays", "-l"}, &displaysOut))
         {
            std::string activeProfile = "Default";
            xfconf_get_string("displays", "/ActiveProfile", activeProfile);
            std::string prefix = "/" + activeProfile + "/";
            for (const auto & line : split_lines(displaysOut))
            {
               if (begins_with(line, prefix))
               {
                  std::string rest = line.substr(prefix.size());
                  if (!rest.empty() && rest.find('/') == std::string::npos)
                  {
                     std::string activeVal;
                     if (xfconf_get_string("displays", (line + "/Active").c_str(), activeVal)
                        && activeVal == "true")
                     {
                        monitors.push_back(rest);
                     }
                  }
               }
            }
         }
         if (!monitors.empty())
         {
            return monitors;
         }

         // Fallback 2: xrandr --listmonitors if installed
         std::string xrandrOut;
         if (run_command({"xrandr", "--listmonitors"}, &xrandrOut))
         {
            for (const auto & line : split_lines(xrandrOut))
            {
               if (line.find(':') == std::string::npos || begins_with(line, "Monitors:"))
                  continue;
               size_t sp = line.rfind(' ');
               if (sp != std::string::npos && sp + 1 < line.size())
               {
                  monitors.push_back(line.substr(sp + 1));
               }
            }
         }

         if (monitors.empty())
         {
            monitors.push_back("0");
         }

         return monitors;
      }


      std::vector<std::string> collect_xfce_wallpaper_properties(
         ::collection::index iMonitorIndex,
         const ::string_array_base & straOutputNames,
         bool bIncludeMissingMonitor)
      {
         std::vector<std::string> properties;
         std::string listOut;
         if (run_command({"xfconf-query", "-c", "xfce4-desktop", "-l"}, &listOut))
         {
            for (const auto & line : split_lines(listOut))
            {
               if (begins_with(line, "/backdrop/")
                  && (ends_with(line, "/last-image") || ends_with(line, "/image-path")))
               {
                  properties.push_back(line);
               }
            }
         }

         auto monitors = discover_xfce_monitors(straOutputNames);

         if (bIncludeMissingMonitor)
         {
            auto add_monitor_prop = [&](const std::string & monName)
            {
               std::string monTag = "/monitor" + monName + "/";
               bool hasMonitor = false;
               for (const auto & prop : properties)
               {
                  if (prop.find(monTag) != std::string::npos)
                  {
                     hasMonitor = true;
                     break;
                  }
               }
               if (!hasMonitor)
               {
                  properties.push_back("/backdrop/screen0/monitor" + monName + "/workspace0/last-image");
               }
            };

            if (iMonitorIndex >= 0 && static_cast<size_t>(iMonitorIndex) < monitors.size())
            {
               add_monitor_prop(monitors[static_cast<size_t>(iMonitorIndex)]);
            }
            else if (properties.empty())
            {
               for (const auto & monName : monitors)
               {
                  add_monitor_prop(monName);
               }
            }
         }

         return properties;
      }


   } // anonymous namespace


   bool is_dark_mode_through_theming()
   {
      auto edesktop = ::windowing::get_eoperating_ambient();
      switch (edesktop)
      {
         case ::windowing::e_operating_ambient_gnome:
         case ::windowing::e_operating_ambient_unity:
            return false;
         case ::windowing::e_operating_ambient_cinnamon:
         case ::windowing::e_operating_ambient_mate:
         case ::windowing::e_operating_ambient_xfce:
         case ::windowing::e_operating_ambient_kde:
            return true;
         default:
            return false;
      }
   }


   ::string theming_ui_name()
   {
      auto edesktop = ::windowing::get_eoperating_ambient();
      switch (edesktop)
      {
         case ::windowing::e_operating_ambient_kde:
            return "KDE Plasma Global Theme";
         case ::windowing::e_operating_ambient_cinnamon:
            return "Linux Mint Cinnamon Global Theme";
         case ::windowing::e_operating_ambient_mate:
            return "MATE GTK Theme";
         case ::windowing::e_operating_ambient_xfce:
            return "XFCE GTK Theme";
         default:
            return "System Theme";
      }
   }


   bool is_wallpaper_associated_with_dark_mode()
   {
      auto edesktop = ::windowing::get_eoperating_ambient();
      return edesktop == ::windowing::e_operating_ambient_gnome
          || edesktop == ::windowing::e_operating_ambient_unity;
   }


   ::string get_wallpaper(::collection::index iMonitorIndex, const ::string_array_base & straOutputNames, bool bDarkMode)
   {
      std::string result;
      auto edesktop = ::windowing::get_eoperating_ambient();

      switch (edesktop)
      {
         case ::windowing::e_operating_ambient_gnome:
         case ::windowing::e_operating_ambient_unity:
            gsettings_get_string(
               "org.gnome.desktop.background",
               bDarkMode ? "picture-uri-dark" : "picture-uri",
               result);
            break;

         case ::windowing::e_operating_ambient_cinnamon:
            gsettings_get_string("org.cinnamon.desktop.background", "picture-uri", result);
            break;

         case ::windowing::e_operating_ambient_mate:
            gsettings_get_string("org.mate.background", "picture-filename", result);
            break;

         case ::windowing::e_operating_ambient_xfce:
         {
            auto properties = collect_xfce_wallpaper_properties(iMonitorIndex, straOutputNames, false);
            auto monitors = discover_xfce_monitors(straOutputNames);

            // Prefer the property belonging to iMonitorIndex if available.
            if (iMonitorIndex >= 0 && static_cast<size_t>(iMonitorIndex) < monitors.size())
            {
               std::string monTag = "/monitor" + monitors[static_cast<size_t>(iMonitorIndex)] + "/";
               for (const auto & prop : properties)
               {
                  if (prop.find(monTag) != std::string::npos && xfconf_get_string("xfce4-desktop", prop.c_str(), result))
                  {
                     break;
                  }
               }
            }
            if (result.empty())
            {
               for (const auto & prop : properties)
               {
                  if (xfconf_get_string("xfce4-desktop", prop.c_str(), result))
                  {
                     break;
                  }
               }
            }
            break;
         }

         default:
            break;
      }

      return strip_file_uri(result).c_str();
   }


   void set_wallpaper(
      ::collection::index iMonitorIndex,
      const ::scoped_string & scopedstrWallpaper,
      const ::string_array_base & straOutputNames,
      bool bDarkMode)
   {
      std::string strPath = trim_copy(std::string(scopedstrWallpaper.begin(), scopedstrWallpaper.end()));
      if (strPath.empty()) return;

      auto edesktop = ::windowing::get_eoperating_ambient();

      switch (edesktop)
      {
         case ::windowing::e_operating_ambient_gnome:
         case ::windowing::e_operating_ambient_unity:
            gsettings_set_string(
               "org.gnome.desktop.background",
               bDarkMode ? "picture-uri-dark" : "picture-uri",
               to_file_uri(strPath));
            break;

         case ::windowing::e_operating_ambient_cinnamon:
            gsettings_set_string("org.cinnamon.desktop.background", "picture-uri", to_file_uri(strPath));
            break;

         case ::windowing::e_operating_ambient_mate:
            gsettings_set_string("org.mate.background", "picture-filename", strPath);
            break;

         case ::windowing::e_operating_ambient_lxde:
            run_command({"pcmanfm", "-w", strPath});
            break;

         case ::windowing::e_operating_ambient_labwc:
            run_command({"swaybg", "-i", strPath, "-m", "fill"});
            break;

         case ::windowing::e_operating_ambient_kde:
            run_command({"plasma-apply-wallpaperimage", strPath});
            break;

         case ::windowing::e_operating_ambient_xfce:
         {
            auto properties = collect_xfce_wallpaper_properties(iMonitorIndex, straOutputNames, true);
            if (properties.empty())
            {
               throw ::exception(error_failed, "No XFCE monitor found for the wallpaper.");
            }

            bool anyApplied = false;
            for (const auto & prop : properties)
            {
               if (!xfconf_set_string("xfce4-desktop", prop.c_str(), strPath))
               {
                  continue;
               }
               anyApplied = true;

               std::string base = prop;
               bool isLegacyImagePath = false;
               if (ends_with(base, "/last-image"))
               {
                  base.erase(base.size() - 11);
               }
               else if (ends_with(base, "/image-path"))
               {
                  base.erase(base.size() - 11);
                  isLegacyImagePath = true;
               }

               std::string styleProp = base + "/image-style";
               std::string existingStyle;
               if (!xfconf_get_string("xfce4-desktop", styleProp.c_str(), existingStyle)
                  || existingStyle == "0")
               {
                  // 5 = Zoomed (XFCE default fill mode)
                  xfconf_set_int("xfce4-desktop", styleProp.c_str(), 5);
               }

               if (isLegacyImagePath)
               {
                  xfconf_set_bool("xfce4-desktop", (base + "/image-show").c_str(), true);
               }
            }

            if (!anyApplied)
            {
               throw ::exception(error_failed, "XFCE rejected the wallpaper setting.");
            }
            break;
         }

         default:
            break;
      }
   }


   ::string get_desktop_theme()
   {
      std::string theme;
      auto edesktop = ::windowing::get_eoperating_ambient();

      switch (edesktop)
      {
         case ::windowing::e_operating_ambient_xfce:
            xfconf_get_string("xsettings", "/Net/ThemeName", theme);
            break;

         case ::windowing::e_operating_ambient_gnome:
         case ::windowing::e_operating_ambient_unity:
            gsettings_get_string("org.gnome.desktop.interface", "gtk-theme", theme);
            break;

         case ::windowing::e_operating_ambient_cinnamon:
            gsettings_get_string("org.cinnamon.desktop.interface", "gtk-theme", theme);
            break;

         case ::windowing::e_operating_ambient_mate:
            gsettings_get_string("org.mate.interface", "gtk-theme", theme);
            break;

         default:
            break;
      }

      return theme.c_str();
   }


   void set_desktop_theme(const ::scoped_string & scopedstrDesktopTheme)
   {
      std::string theme = trim_copy(std::string(scopedstrDesktopTheme.begin(), scopedstrDesktopTheme.end()));
      if (theme.empty()) return;

      auto edesktop = ::windowing::get_eoperating_ambient();

      switch (edesktop)
      {
         case ::windowing::e_operating_ambient_xfce:
            if (!xfconf_set_string("xsettings", "/Net/ThemeName", theme))
            {
               throw ::exception(error_failed, "XFCE rejected the theme setting.");
            }
            break;

         case ::windowing::e_operating_ambient_gnome:
         case ::windowing::e_operating_ambient_unity:
            gsettings_set_string("org.gnome.desktop.interface", "gtk-theme", theme);
            gsettings_set_string("org.gnome.desktop.wm.preferences", "theme", theme);
            break;

         case ::windowing::e_operating_ambient_cinnamon:
            gsettings_set_string("org.cinnamon.desktop.interface", "gtk-theme", theme);
            break;

         case ::windowing::e_operating_ambient_mate:
            gsettings_set_string("org.mate.interface", "gtk-theme", theme);
            break;

         default:
            break;
      }
   }


   void set_desktop_icon_theme(const ::scoped_string & scopedstrDesktopIconTheme)
   {
      std::string iconTheme = trim_copy(std::string(scopedstrDesktopIconTheme.begin(), scopedstrDesktopIconTheme.end()));
      if (iconTheme.empty()) return;

      auto edesktop = ::windowing::get_eoperating_ambient();

      switch (edesktop)
      {
         case ::windowing::e_operating_ambient_xfce:
            xfconf_set_string("xsettings", "/Net/IconThemeName", iconTheme);
            break;

         case ::windowing::e_operating_ambient_gnome:
         case ::windowing::e_operating_ambient_unity:
            gsettings_set_string("org.gnome.desktop.interface", "icon-theme", iconTheme);
            break;

         case ::windowing::e_operating_ambient_cinnamon:
            gsettings_set_string("org.cinnamon.desktop.interface", "icon-theme", iconTheme);
            break;

         case ::windowing::e_operating_ambient_mate:
            gsettings_set_string("org.mate.interface", "icon-theme", iconTheme);
            break;

         default:
            break;
      }
   }


   bool detect_dark_mode()
   {
      auto edesktop = ::windowing::get_eoperating_ambient();

      if (edesktop == ::windowing::e_operating_ambient_xfce)
      {
         std::string theme;
         if (xfconf_get_string("xsettings", "/Net/ThemeName", theme))
         {
            return icontains(theme, "dark");
         }
      }

      if (edesktop == ::windowing::e_operating_ambient_gnome
         || edesktop == ::windowing::e_operating_ambient_unity)
      {
         std::string scheme;
         if (gsettings_get_string("org.gnome.desktop.interface", "color-scheme", scheme))
         {
            return icontains(scheme, "dark");
         }
         std::string theme;
         if (gsettings_get_string("org.gnome.desktop.interface", "gtk-theme", theme))
         {
            return icontains(theme, "dark");
         }
      }

      if (edesktop == ::windowing::e_operating_ambient_cinnamon)
      {
         std::string theme;
         if (gsettings_get_string("org.cinnamon.desktop.interface", "gtk-theme", theme))
         {
            return icontains(theme, "dark");
         }
      }

      if (edesktop == ::windowing::e_operating_ambient_mate)
      {
         std::string theme;
         if (gsettings_get_string("org.mate.interface", "gtk-theme", theme))
         {
            return icontains(theme, "dark");
         }
      }

      bool bPortalDark = false;
      if (query_portal_dark_mode(bPortalDark))
      {
         return bPortalDark;
      }

      std::string scheme;
      if (gsettings_get_string("org.gnome.desktop.interface", "color-scheme", scheme))
      {
         return icontains(scheme, "dark");
      }

      return false;
   }


   void apply_dark_mode(bool bDarkMode, const ::scoped_string & scopedstrPreferredTheme)
   {
      auto edesktop = ::windowing::get_eoperating_ambient();
      std::string preferred(scopedstrPreferredTheme.begin(), scopedstrPreferredTheme.end());

      switch (edesktop)
      {
         case ::windowing::e_operating_ambient_xfce:
         {
            std::string theme = resolve_xfce_theme_for_dark_mode(bDarkMode, preferred);
            if (!xfconf_set_string("xsettings", "/Net/ThemeName", theme))
            {
               throw ::exception(error_failed, "XFCE rejected the appearance setting.");
            }
            // Best-effort sync of GNOME/portal color-scheme so GTK4/libadwaita/browsers follow too.
            gsettings_set_string("org.gnome.desktop.interface", "color-scheme", bDarkMode ? "prefer-dark" : "default");
            break;
         }

         case ::windowing::e_operating_ambient_gnome:
         case ::windowing::e_operating_ambient_unity:
            gsettings_set_string("org.gnome.desktop.interface", "color-scheme", bDarkMode ? "prefer-dark" : "default");
            break;

         case ::windowing::e_operating_ambient_cinnamon:
         {
            std::string theme = trim_copy(preferred);
            if (!theme.empty())
            {
               gsettings_set_string("org.cinnamon.desktop.interface", "gtk-theme", theme);
            }
            gsettings_set_string("org.gnome.desktop.interface", "color-scheme", bDarkMode ? "prefer-dark" : "default");
            break;
         }

         case ::windowing::e_operating_ambient_mate:
         {
            std::string theme = trim_copy(preferred);
            if (!theme.empty())
            {
               gsettings_set_string("org.mate.interface", "gtk-theme", theme);
            }
            gsettings_set_string("org.gnome.desktop.interface", "color-scheme", bDarkMode ? "prefer-dark" : "default");
            break;
         }

         default:
            gsettings_set_string("org.gnome.desktop.interface", "color-scheme", bDarkMode ? "prefer-dark" : "default");
            break;
      }
   }


} // namespace windowing_jammy
