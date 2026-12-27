#include "acme/_start.h"
#include "aura/_.h"
#include "jammy_desktop_integration.h"
#include "acme/constant/windowing2.h"
#include "acme/windowing/_.h"
#include <gio/gio.h>
#include <glib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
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


      std::string unquote_ini_value(const std::string & raw)
      {
         std::string s = trim_copy(raw);
         if (s.size() >= 2 && s.front() == '"' && s.back() == '"')
         {
            std::string out;
            out.reserve(s.size() - 2);
            for (size_t i = 1; i + 1 < s.size(); ++i)
            {
               if (s[i] == '\\' && i + 2 < s.size())
               {
                  char next = s[i + 1];
                  if (next == '"' || next == '\\')
                  {
                     out.push_back(next);
                     ++i;
                     continue;
                  }
               }
               out.push_back(s[i]);
            }
            return out;
         }
         return s;
      }


      bool read_ini_value(
         const std::string & filePath,
         const std::string & section,
         const std::string & key,
         std::string & outValue)
      {
         gchar * contents = nullptr;
         gsize length = 0;
         if (!g_file_get_contents(filePath.c_str(), &contents, &length, nullptr) || !contents)
         {
            return false;
         }

         std::string text(contents, length);
         g_free(contents);

         std::string currentSection;
         size_t pos = 0;
         while (pos < text.size())
         {
            size_t nl = text.find('\n', pos);
            if (nl == std::string::npos) nl = text.size();
            std::string line = text.substr(pos, nl - pos);
            if (!line.empty() && line.back() == '\r') line.pop_back();
            pos = nl + 1;

            std::string trimmed = trim_copy(line);
            if (trimmed.empty() || trimmed[0] == '#' || trimmed[0] == ';')
            {
               continue;
            }
            if (trimmed.size() >= 2 && trimmed.front() == '[' && trimmed.back() == ']')
            {
               currentSection = trim_copy(trimmed.substr(1, trimmed.size() - 2));
               continue;
            }
            if (currentSection == section)
            {
               size_t eq = line.find('=');
               if (eq != std::string::npos && trim_copy(line.substr(0, eq)) == key)
               {
                  outValue = unquote_ini_value(line.substr(eq + 1));
                  return true;
               }
            }
         }

         return false;
      }


      std::vector<std::pair<std::string, std::string>> read_ini_section(
         const std::string & filePath,
         const std::string & section)
      {
         std::vector<std::pair<std::string, std::string>> entries;
         gchar * contents = nullptr;
         gsize length = 0;
         if (!g_file_get_contents(filePath.c_str(), &contents, &length, nullptr) || !contents)
         {
            return entries;
         }

         std::string text(contents, length);
         g_free(contents);

         std::string currentSection;
         size_t pos = 0;
         while (pos < text.size())
         {
            size_t nl = text.find('\n', pos);
            if (nl == std::string::npos) nl = text.size();
            std::string line = text.substr(pos, nl - pos);
            if (!line.empty() && line.back() == '\r') line.pop_back();
            pos = nl + 1;

            std::string trimmed = trim_copy(line);
            if (trimmed.empty() || trimmed[0] == '#' || trimmed[0] == ';')
            {
               continue;
            }
            if (trimmed.size() >= 2 && trimmed.front() == '[' && trimmed.back() == ']')
            {
               currentSection = trim_copy(trimmed.substr(1, trimmed.size() - 2));
               continue;
            }
            if (currentSection == section)
            {
               size_t eq = line.find('=');
               if (eq != std::string::npos)
               {
                  std::string k = trim_copy(line.substr(0, eq));
                  if (!k.empty())
                  {
                     entries.emplace_back(std::move(k), unquote_ini_value(line.substr(eq + 1)));
                  }
               }
            }
         }

         return entries;
      }


      struct IniSectionUpdate
      {
         std::string section;
         std::vector<std::pair<std::string, std::string>> entries;
      };


      bool write_ini_sections(const std::string & filePath, const std::vector<IniSectionUpdate> & sectionUpdates)
      {
         gchar * dir = g_path_get_dirname(filePath.c_str());
         if (dir)
         {
            if (g_mkdir_with_parents(dir, 0700) != 0)
            {
               g_free(dir);
               return false;
            }
            g_free(dir);
         }

         std::vector<std::string> lines;
         gchar * contents = nullptr;
         gsize length = 0;
         if (g_file_get_contents(filePath.c_str(), &contents, &length, nullptr) && contents)
         {
            std::string text(contents, length);
            g_free(contents);
            size_t pos = 0;
            while (pos < text.size())
            {
               size_t nl = text.find('\n', pos);
               if (nl == std::string::npos) nl = text.size();
               std::string line = text.substr(pos, nl - pos);
               if (!line.empty() && line.back() == '\r') line.pop_back();
               lines.push_back(std::move(line));
               pos = nl + 1;
            }
         }

         for (const auto & update : sectionUpdates)
         {
            if (update.entries.empty()) continue;

            std::vector<bool> applied(update.entries.size(), false);
            bool sectionFound = false;
            bool inSection = false;
            size_t insertPos = lines.size();

            for (size_t i = 0; i < lines.size(); ++i)
            {
               std::string trimmed = trim_copy(lines[i]);
               if (trimmed.size() >= 2 && trimmed.front() == '[' && trimmed.back() == ']')
               {
                  if (inSection)
                  {
                     insertPos = i;
                     while (insertPos > 0 && trim_copy(lines[insertPos - 1]).empty())
                     {
                        --insertPos;
                     }
                     inSection = false;
                     break;
                  }
                  if (trim_copy(trimmed.substr(1, trimmed.size() - 2)) == update.section)
                  {
                     sectionFound = true;
                     inSection = true;
                  }
                  continue;
               }

               if (inSection && !trimmed.empty() && trimmed[0] != '#' && trimmed[0] != ';')
               {
                  size_t eq = lines[i].find('=');
                  if (eq != std::string::npos)
                  {
                     std::string k = trim_copy(lines[i].substr(0, eq));
                     for (size_t u = 0; u < update.entries.size(); ++u)
                     {
                        if (k == update.entries[u].first)
                        {
                           lines[i] = update.entries[u].first + "=" + update.entries[u].second;
                           applied[u] = true;
                           break;
                        }
                     }
                  }
               }
            }

            if (sectionFound)
            {
               if (inSection)
               {
                  insertPos = lines.size();
                  while (insertPos > 0 && trim_copy(lines[insertPos - 1]).empty())
                  {
                     --insertPos;
                  }
               }
               std::vector<std::string> toInsert;
               for (size_t u = 0; u < update.entries.size(); ++u)
               {
                  if (!applied[u])
                  {
                     toInsert.push_back(update.entries[u].first + "=" + update.entries[u].second);
                  }
               }
               if (!toInsert.empty())
               {
                  lines.insert(lines.begin() + static_cast<std::ptrdiff_t>(insertPos), toInsert.begin(), toInsert.end());
               }
            }
            else
            {
               if (!lines.empty() && !trim_copy(lines.back()).empty())
               {
                  lines.emplace_back();
               }
               lines.push_back("[" + update.section + "]");
               for (const auto & kv : update.entries)
               {
                  lines.push_back(kv.first + "=" + kv.second);
               }
            }
         }

         std::string out;
         for (const auto & line : lines)
         {
            out += line;
            out.push_back('\n');
         }

         return g_file_set_contents(filePath.c_str(), out.c_str(), static_cast<gssize>(out.size()), nullptr) == TRUE;
      }


      std::vector<std::string> xdg_config_search_dirs()
      {
         std::vector<std::string> dirs;
         if (const gchar * userDir = g_get_user_config_dir(); userDir && *userDir)
         {
            dirs.emplace_back(userDir);
         }
         const gchar * const * sysDirs = g_get_system_config_dirs();
         if (sysDirs)
         {
            for (const gchar * const * p = sysDirs; *p; ++p)
            {
               if (**p)
               {
                  std::string d(*p);
                  if (std::find(dirs.begin(), dirs.end(), d) == dirs.end())
                  {
                     dirs.push_back(std::move(d));
                  }
               }
            }
         }
         return dirs;
      }


      std::vector<std::string> xdg_data_search_dirs()
      {
         std::vector<std::string> dirs;
         if (const gchar * userDir = g_get_user_data_dir(); userDir && *userDir)
         {
            dirs.emplace_back(userDir);
         }
         const gchar * const * sysDirs = g_get_system_data_dirs();
         if (sysDirs)
         {
            for (const gchar * const * p = sysDirs; *p; ++p)
            {
               if (**p)
               {
                  std::string d(*p);
                  if (std::find(dirs.begin(), dirs.end(), d) == dirs.end())
                  {
                     dirs.push_back(std::move(d));
                  }
               }
            }
         }
         return dirs;
      }


      std::string build_path(const std::string & base, const char * rel1, const char * rel2 = nullptr, const char * rel3 = nullptr)
      {
         gchar * joined = g_build_filename(base.c_str(), rel1, rel2, rel3, nullptr);
         std::string result = joined ? joined : "";
         g_free(joined);
         return result;
      }


      bool is_dark_hex_color(const std::string & rawHex, bool & bDarkOut)
      {
         std::string s = trim_copy(rawHex);
         if (!s.empty() && s.front() == '#') s.erase(0, 1);
         if (s.size() == 8)
         {
            // #AARRGGBB -> RRGGBB
            s = s.substr(2);
         }
         if (s.size() != 6) return false;

         unsigned int r = 0, g = 0, b = 0;
         if (std::sscanf(s.c_str(), "%2x%2x%2x", &r, &g, &b) != 3)
         {
            return false;
         }
         double luminance = 0.299 * static_cast<double>(r) + 0.587 * static_cast<double>(g) + 0.114 * static_cast<double>(b);
         bDarkOut = (luminance < 128.0);
         return true;
      }


      bool read_pcmanfm_qt_setting(const std::string & section, const std::string & key, std::string & outValue)
      {
         const char * profiles[] = {"lxqt", "default"};
         for (const auto & dir : xdg_config_search_dirs())
         {
            for (const char * profile : profiles)
            {
               std::string path = build_path(dir, "pcmanfm-qt", profile, "settings.conf");
               std::string val;
               if (read_ini_value(path, section, key, val) && !val.empty())
               {
                  outValue = std::move(val);
                  return true;
               }
            }
         }
         return false;
      }


      std::string get_lxqt_wallpaper(::collection::index iMonitorIndex, const ::string_array_base & straOutputNames)
      {
         std::string perScreen;
         if (read_pcmanfm_qt_setting("Desktop", "PerScreenWallpaper", perScreen)
            && to_lower_copy(perScreen) == "true"
            && iMonitorIndex >= 0
            && iMonitorIndex < straOutputNames.get_count())
         {
            std::string outputName = trim_copy(straOutputNames[iMonitorIndex].c_str());
            if (!outputName.empty() && outputName != "default")
            {
               std::string perScreenWallpaper;
               if (read_pcmanfm_qt_setting(outputName, "Wallpaper", perScreenWallpaper))
               {
                  return perScreenWallpaper;
               }
            }
         }

         std::string wallpaper;
         read_pcmanfm_qt_setting("Desktop", "Wallpaper", wallpaper);
         return wallpaper;
      }


      bool pcmanfm_qt_dbus_set_wallpaper(const std::string & strPath, const std::string & strMode)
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
            "org.pcmanfm.PCManFM",
            "/Application",
            "org.pcmanfm.Application",
            "setWallpaper",
            g_variant_new("(ss)", strPath.c_str(), strMode.c_str()),
            nullptr,
            G_DBUS_CALL_FLAGS_NONE,
            5000,
            nullptr,
            &error);

         g_object_unref(conn);

         if (!reply)
         {
            g_clear_error(&error);
            return false;
         }

         g_variant_unref(reply);
         return true;
      }


      bool set_lxqt_wallpaper(const std::string & strPath)
      {
         std::string currentMode;
         read_pcmanfm_qt_setting("Desktop", "WallpaperMode", currentMode);
         std::string lowerMode = to_lower_copy(trim_copy(currentMode));
         std::string desiredMode = (lowerMode.empty() || lowerMode == "color") ? "zoom" : "";

         if (pcmanfm_qt_dbus_set_wallpaper(strPath, desiredMode))
         {
            return true;
         }

         std::vector<std::string> args = {"pcmanfm-qt", "--set-wallpaper", strPath};
         if (!desiredMode.empty())
         {
            args.emplace_back("--wallpaper-mode");
            args.push_back(desiredMode);
         }
         if (run_command(args))
         {
            return true;
         }

         if (const gchar * wayland = g_getenv("WAYLAND_DISPLAY"); wayland && *wayland)
         {
            if (run_command({"swaybg", "-i", strPath, "-m", "fill"}))
            {
               return true;
            }
         }

         return false;
      }


      bool read_lxqt_conf_value(const std::string & section, const std::string & key, std::string & outValue)
      {
         for (const auto & dir : xdg_config_search_dirs())
         {
            std::string path = build_path(dir, "lxqt", "lxqt.conf");
            std::string val;
            if (read_ini_value(path, section, key, val) && !val.empty())
            {
               outValue = std::move(val);
               return true;
            }
         }
         std::string val;
         if (read_ini_value("/usr/share/lxqt/lxqt.conf", section, key, val) && !val.empty())
         {
            outValue = std::move(val);
            return true;
         }
         return false;
      }


      std::string read_lxqt_system_default_theme()
      {
         const gchar * const * sysDirs = g_get_system_config_dirs();
         if (sysDirs)
         {
            for (const gchar * const * p = sysDirs; *p; ++p)
            {
               if (**p)
               {
                  std::string val;
                  if (read_ini_value(build_path(*p, "lxqt", "lxqt.conf"), "General", "theme", val) && !val.empty())
                  {
                     return val;
                  }
               }
            }
         }
         std::string val;
         read_ini_value("/usr/share/lxqt/lxqt.conf", "General", "theme", val);
         return val;
      }


      bool lxqt_theme_exists(const std::string & themeName)
      {
         if (themeName.empty()) return false;
         for (const auto & dir : xdg_data_search_dirs())
         {
            std::string path = build_path(dir, "lxqt", "themes", themeName.c_str());
            if (g_file_test(path.c_str(), G_FILE_TEST_IS_DIR) == TRUE)
            {
               return true;
            }
         }
         return false;
      }


      std::string find_lxqt_palette_file(const std::string & paletteName)
      {
         if (paletteName.empty()) return {};
         std::string targetLower = to_lower_copy(paletteName);

         for (const auto & dir : xdg_data_search_dirs())
         {
            std::string palDir = build_path(dir, "lxqt", "palettes");
            GDir * d = g_dir_open(palDir.c_str(), 0, nullptr);
            if (!d) continue;
            while (const gchar * name = g_dir_read_name(d))
            {
               if (to_lower_copy(name) == targetLower)
               {
                  std::string fullPath = build_path(palDir, name);
                  if (g_file_test(fullPath.c_str(), G_FILE_TEST_IS_REGULAR) == TRUE)
                  {
                     g_dir_close(d);
                     return fullPath;
                  }
               }
            }
            g_dir_close(d);
         }
         return {};
      }


      bool is_lxqt_theme_dark(const std::string & themeName)
      {
         std::string paletteFile = find_lxqt_palette_file(themeName);
         if (!paletteFile.empty())
         {
            std::string color;
            bool bDark = false;
            if ((read_ini_value(paletteFile, "Palette", "window_color", color)
               || read_ini_value(paletteFile, "Palette", "base_color", color))
               && is_dark_hex_color(color, bDark))
            {
               return bDark;
            }
         }
         return icontains(themeName, "dark");
      }


      bool detect_lxqt_dark_mode(bool & bDarkOut)
      {
         std::string paletteOverride;
         if (read_lxqt_conf_value("General", "palette_override", paletteOverride)
            && to_lower_copy(paletteOverride) == "true")
         {
            std::string color;
            if ((read_lxqt_conf_value("Palette", "window_color", color)
               || read_lxqt_conf_value("Palette", "base_color", color))
               && is_dark_hex_color(color, bDarkOut))
            {
               return true;
            }
         }

         std::string theme;
         if (read_lxqt_conf_value("General", "theme", theme))
         {
            bDarkOut = is_lxqt_theme_dark(theme);
            return true;
         }

         return false;
      }


      bool apply_lxqt_theme(const std::string & themeName, bool bHasDarkHint, bool bDarkHint)
      {
         const gchar * userConfig = g_get_user_config_dir();
         if (!userConfig || !*userConfig) return false;

         std::string confPath = build_path(userConfig, "lxqt", "lxqt.conf");
         std::vector<IniSectionUpdate> updates;

         IniSectionUpdate generalUpdate;
         generalUpdate.section = "General";
         generalUpdate.entries.emplace_back("__userfile__", "true");
         generalUpdate.entries.emplace_back("theme", themeName);

         std::string paletteFile = find_lxqt_palette_file(themeName);
         if (paletteFile.empty() && (bHasDarkHint || to_lower_copy(themeName) != "system"))
         {
            bool bDark = bHasDarkHint ? bDarkHint : is_lxqt_theme_dark(themeName);
            paletteFile = find_lxqt_palette_file(bDark ? "Dark" : "Light");
         }

         if (!paletteFile.empty())
         {
            auto paletteEntries = read_ini_section(paletteFile, "Palette");
            if (!paletteEntries.empty())
            {
               generalUpdate.entries.emplace_back("palette_override", "true");
               updates.push_back(std::move(generalUpdate));
               updates.push_back({"Palette", std::move(paletteEntries)});
               return write_ini_sections(confPath, updates);
            }
         }
         else if (to_lower_copy(themeName) == "system")
         {
            generalUpdate.entries.emplace_back("palette_override", "false");
         }

         updates.push_back(std::move(generalUpdate));
         return write_ini_sections(confPath, updates);
      }


      std::string resolve_lxqt_theme_for_dark_mode(bool bDarkMode, const std::string & preferredTheme)
      {
         std::string trimmedPreferred = trim_copy(preferredTheme);
         if (!trimmedPreferred.empty() && lxqt_theme_exists(trimmedPreferred))
         {
            return trimmedPreferred;
         }

         std::string currentTheme;
         if (read_lxqt_conf_value("General", "theme", currentTheme) && !currentTheme.empty())
         {
            if (is_lxqt_theme_dark(currentTheme) == bDarkMode)
            {
               return currentTheme;
            }
         }

         if (bDarkMode)
         {
            const char * darkCandidates[] = {"dark", "Valendas", "Leech", "ambiance", "Arch-Colors"};
            for (const char * candidate : darkCandidates)
            {
               if (lxqt_theme_exists(candidate)) return candidate;
            }
            return "dark";
         }

         std::string defaultTheme = read_lxqt_system_default_theme();
         if (!defaultTheme.empty() && !is_lxqt_theme_dark(defaultTheme) && lxqt_theme_exists(defaultTheme))
         {
            return defaultTheme;
         }

         const char * lightCandidates[] = {"light", "frost", "Clearlooks", "KDE-Plasma", "debian"};
         for (const char * candidate : lightCandidates)
         {
            if (lxqt_theme_exists(candidate)) return candidate;
         }
         return "light";
      }


      bool set_lxqt_icon_theme(const std::string & iconTheme)
      {
         const gchar * userConfig = g_get_user_config_dir();
         if (!userConfig || !*userConfig) return false;

         std::string confPath = build_path(userConfig, "lxqt", "lxqt.conf");
         return write_ini_sections(confPath, {
            {"General", {{"__userfile__", "true"}, {"icon_theme", iconTheme}}}
         });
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
         case ::windowing::e_operating_ambient_lxqt:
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
         case ::windowing::e_operating_ambient_lxqt:
            return "LXQt Theme";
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

         case ::windowing::e_operating_ambient_lxqt:
            result = get_lxqt_wallpaper(iMonitorIndex, straOutputNames);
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

         case ::windowing::e_operating_ambient_lxqt:
            if (!set_lxqt_wallpaper(strPath))
            {
               throw ::exception(error_failed, "LXQt rejected the wallpaper setting.");
            }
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

         case ::windowing::e_operating_ambient_lxqt:
            read_lxqt_conf_value("General", "theme", theme);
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

         case ::windowing::e_operating_ambient_lxqt:
            if (!apply_lxqt_theme(theme, false, false))
            {
               throw ::exception(error_failed, "LXQt rejected the theme setting.");
            }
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

         case ::windowing::e_operating_ambient_lxqt:
            set_lxqt_icon_theme(iconTheme);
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

      if (edesktop == ::windowing::e_operating_ambient_lxqt)
      {
         bool bLxqtDark = false;
         if (detect_lxqt_dark_mode(bLxqtDark))
         {
            return bLxqtDark;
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

         case ::windowing::e_operating_ambient_lxqt:
         {
            std::string theme = resolve_lxqt_theme_for_dark_mode(bDarkMode, preferred);
            if (!apply_lxqt_theme(theme, true, bDarkMode))
            {
               throw ::exception(error_failed, "LXQt rejected the appearance setting.");
            }
            gsettings_set_string("org.gnome.desktop.interface", "color-scheme", bDarkMode ? "prefer-dark" : "default");
            break;
         }

         default:
            gsettings_set_string("org.gnome.desktop.interface", "color-scheme", bDarkMode ? "prefer-dark" : "default");
            break;
      }
   }


   namespace
   {

      struct fdo_icon_dir
      {
         std::string subdir;
         int size = 0;
         int min_size = 0;
         int max_size = 0;
         int scale = 1;
         int threshold = 2;
         std::string type; // Fixed, Scalable, Threshold
      };

      struct fdo_icon_theme
      {
         std::string name;
         std::vector<std::string> inherits;
         std::vector<fdo_icon_dir> dirs;
         bool loaded = false;
      };

      std::vector<std::string> get_icon_base_dirs()
      {
         std::vector<std::string> dirs;
         auto add_unique = [&](const std::string & p) {
            if (p.empty()) return;
            if (std::find(dirs.begin(), dirs.end(), p) == dirs.end() && ::access(p.c_str(), R_OK | X_OK) == 0)
            {
               dirs.push_back(p);
            }
         };

         const char * home = std::getenv("HOME");
         if (home && *home)
         {
            add_unique(std::string(home) + "/.icons");
         }

         const char * xdg_data_home = std::getenv("XDG_DATA_HOME");
         if (xdg_data_home && *xdg_data_home)
         {
            add_unique(std::string(xdg_data_home) + "/icons");
         }
         else if (home && *home)
         {
            add_unique(std::string(home) + "/.local/share/icons");
         }

         const char * xdg_data_dirs = std::getenv("XDG_DATA_DIRS");
         if (xdg_data_dirs && *xdg_data_dirs)
         {
            std::string s(xdg_data_dirs);
            size_t pos = 0;
            while (pos <= s.size())
            {
               size_t colon = s.find(':', pos);
               std::string entry = s.substr(pos, colon == std::string::npos ? std::string::npos : colon - pos);
               while (entry.size() > 1 && entry.back() == '/') entry.pop_back();
               if (!entry.empty()) add_unique(entry + "/icons");
               if (colon == std::string::npos) break;
               pos = colon + 1;
            }
         }

         add_unique("/usr/local/share/icons");
         add_unique("/usr/share/icons");
         return dirs;
      }

      std::string read_ini_key(const std::string & filePath, const std::string & targetSection, const std::string & targetKey)
      {
         std::ifstream in(filePath);
         if (!in.is_open()) return {};
         std::string line;
         std::string section;
         while (std::getline(in, line))
         {
            std::string t = trim_copy(line);
            if (t.empty() || t[0] == '#' || t[0] == ';') continue;
            if (t.front() == '[' && t.back() == ']')
            {
               section = trim_copy(t.substr(1, t.size() - 2));
               continue;
            }
            if (!targetSection.empty() && section != targetSection) continue;
            auto eq = t.find('=');
            if (eq == std::string::npos) continue;
            std::string key = trim_copy(t.substr(0, eq));
            if (key == targetKey)
            {
               return trim_copy(t.substr(eq + 1));
            }
         }
         return {};
      }

      std::string detect_active_icon_theme()
      {
         const char * home = std::getenv("HOME");
         if (home && *home)
         {
            std::string kdeTheme = read_ini_key(std::string(home) + "/.config/kdeglobals", "Icons", "Theme");
            if (!kdeTheme.empty()) return kdeTheme;

            std::string gtk4Theme = read_ini_key(std::string(home) + "/.config/gtk-4.0/settings.ini", "Settings", "gtk-icon-theme-name");
            if (!gtk4Theme.empty()) return gtk4Theme;

            std::string gtk3Theme = read_ini_key(std::string(home) + "/.config/gtk-3.0/settings.ini", "Settings", "gtk-icon-theme-name");
            if (!gtk3Theme.empty()) return gtk3Theme;
         }
         return detect_dark_mode() ? "breeze-dark" : "breeze";
      }

      fdo_icon_theme load_fdo_theme(const std::string & themeName, const std::vector<std::string> & baseDirs)
      {
         fdo_icon_theme theme;
         theme.name = themeName;
         theme.loaded = true;

         for (const auto & base : baseDirs)
         {
            std::string indexPath = base + "/" + themeName + "/index.theme";
            std::ifstream in(indexPath);
            if (!in.is_open()) continue;

            std::string line;
            std::string section;
            std::unordered_map<std::string, fdo_icon_dir> dirMap;
            std::vector<std::string> dirOrder;

            auto parse_list = [](const std::string & val) {
               std::vector<std::string> out;
               size_t pos = 0;
               while (pos <= val.size())
               {
                  size_t comma = val.find(',', pos);
                  std::string item = trim_copy(val.substr(pos, comma == std::string::npos ? std::string::npos : comma - pos));
                  if (!item.empty()) out.push_back(item);
                  if (comma == std::string::npos) break;
                  pos = comma + 1;
               }
               return out;
            };

            while (std::getline(in, line))
            {
               std::string t = trim_copy(line);
               if (t.empty() || t[0] == '#' || t[0] == ';') continue;
               if (t.front() == '[' && t.back() == ']')
               {
                  section = trim_copy(t.substr(1, t.size() - 2));
                  continue;
               }
               auto eq = t.find('=');
               if (eq == std::string::npos) continue;
               std::string key = trim_copy(t.substr(0, eq));
               std::string val = trim_copy(t.substr(eq + 1));

               if (section == "Icon Theme")
               {
                  if (key == "Inherits")
                  {
                     for (auto & inh : parse_list(val))
                     {
                        if (std::find(theme.inherits.begin(), theme.inherits.end(), inh) == theme.inherits.end())
                           theme.inherits.push_back(inh);
                     }
                  }
                  else if (key == "Directories" || key == "ScaledDirectories")
                  {
                     for (auto & d : parse_list(val))
                     {
                        if (dirMap.find(d) == dirMap.end())
                        {
                           fdo_icon_dir idir;
                           idir.subdir = d;
                           dirMap[d] = idir;
                           dirOrder.push_back(d);
                        }
                     }
                  }
               }
               else if (!section.empty())
               {
                  auto it = dirMap.find(section);
                  if (it != dirMap.end())
                  {
                     if (key == "Size") it->second.size = std::atoi(val.c_str());
                     else if (key == "MinSize") it->second.min_size = std::atoi(val.c_str());
                     else if (key == "MaxSize") it->second.max_size = std::atoi(val.c_str());
                     else if (key == "Scale") it->second.scale = std::max(1, std::atoi(val.c_str()));
                     else if (key == "Threshold") it->second.threshold = std::atoi(val.c_str());
                     else if (key == "Type") it->second.type = val;
                  }
               }
            }

            for (const auto & d : dirOrder)
            {
               auto & entry = dirMap[d];
               if (entry.size > 0)
               {
                  if (entry.min_size <= 0) entry.min_size = entry.size;
                  if (entry.max_size <= 0) entry.max_size = entry.size;
                  theme.dirs.push_back(entry);
               }
            }
            break;
         }

         return theme;
      }

      int icon_dir_distance(const fdo_icon_dir & d, int requestedSize)
      {
         int penalty = (d.scale > 1) ? 500 : 0;
         if (d.type == "Scalable")
         {
            if (requestedSize >= d.min_size && requestedSize <= d.max_size)
               return penalty + std::abs(d.size - requestedSize) / 8;
            if (requestedSize < d.min_size)
               return penalty + (d.min_size - requestedSize) + 20;
            return penalty + (requestedSize - d.max_size) + 20;
         }
         if (d.type == "Threshold")
         {
            if (std::abs(d.size - requestedSize) <= d.threshold)
               return penalty + std::abs(d.size - requestedSize);
            return penalty + std::abs(d.size - requestedSize) + 10;
         }
         // Fixed or unspecified
         return penalty + std::abs(d.size - requestedSize);
      }

      std::string lookup_icon_in_themes(const std::vector<std::string> & iconNames, int size)
      {
         static std::mutex s_mutex;
         static std::vector<std::string> s_baseDirs;
         static std::unordered_map<std::string, fdo_icon_theme> s_themes;
         static std::unordered_map<std::string, std::string> s_cache;
         static std::string s_activeTheme;

         std::lock_guard<std::mutex> lock(s_mutex);

         if (s_baseDirs.empty())
         {
            s_baseDirs = get_icon_base_dirs();
         }
         if (s_activeTheme.empty())
         {
            s_activeTheme = detect_active_icon_theme();
         }

         std::string cacheKey = s_activeTheme + "|" + std::to_string(size);
         for (const auto & n : iconNames)
         {
            cacheKey += "|" + n;
         }
         if (auto it = s_cache.find(cacheKey); it != s_cache.end())
         {
            return it->second;
         }

         // Build ordered theme list via BFS over Inherits
         std::vector<std::string> queue;
         std::unordered_set<std::string> seen;
         auto push_theme = [&](const std::string & t) {
            if (!t.empty() && seen.insert(t).second) queue.push_back(t);
         };

         push_theme(s_activeTheme);
         for (size_t i = 0; i < queue.size(); ++i)
         {
            const std::string tname = queue[i];
            if (s_themes.find(tname) == s_themes.end())
            {
               s_themes[tname] = load_fdo_theme(tname, s_baseDirs);
            }
            for (const auto & inh : s_themes[tname].inherits)
            {
               push_theme(inh);
            }
         }
         push_theme("breeze");
         push_theme("Adwaita");
         push_theme("oxygen");
         push_theme("Tango");
         push_theme("hicolor");

         // Pass 1: prefer raster .png across the theme chain (avoids CSS currentColor/style issues in nanosvg).
         // Pass 2: fall back to .svg across the theme chain when no .png is available.
         for (int pass = 0; pass < 2; ++pass)
         {
            const char * ext = (pass == 0) ? ".png" : ".svg";

            for (const auto & tname : queue)
            {
               if (s_themes.find(tname) == s_themes.end())
               {
                  s_themes[tname] = load_fdo_theme(tname, s_baseDirs);
               }
               const auto & theme = s_themes[tname];
               if (theme.dirs.empty()) continue;

               std::vector<const fdo_icon_dir *> sortedDirs;
               sortedDirs.reserve(theme.dirs.size());
               for (const auto & d : theme.dirs) sortedDirs.push_back(&d);
               std::stable_sort(sortedDirs.begin(), sortedDirs.end(), [size](const fdo_icon_dir * a, const fdo_icon_dir * b) {
                  return icon_dir_distance(*a, size) < icon_dir_distance(*b, size);
               });

               for (const auto & name : iconNames)
               {
                  for (const auto * dir : sortedDirs)
                  {
                     for (const auto & base : s_baseDirs)
                     {
                        std::string iconPath = base + "/" + tname + "/" + dir->subdir + "/" + name + ext;
                        if (::access(iconPath.c_str(), R_OK) == 0)
                        {
                           s_cache[cacheKey] = iconPath;
                           return iconPath;
                        }
                     }
                  }
               }
            }
         }

         s_cache[cacheKey] = {};
         return {};
      }

      void collect_gicon_names(GIcon * gicon, std::vector<std::string> & names, std::string & directFilePath)
      {
         if (!gicon) return;
         if (G_IS_EMBLEMED_ICON(gicon))
         {
            collect_gicon_names(g_emblemed_icon_get_icon(G_EMBLEMED_ICON(gicon)), names, directFilePath);
            return;
         }
         if (G_IS_FILE_ICON(gicon))
         {
            GFile * f = g_file_icon_get_file(G_FILE_ICON(gicon));
            if (f)
            {
               if (char * p = g_file_get_path(f))
               {
                  if (::access(p, R_OK) == 0)
                     directFilePath = p;
                  g_free(p);
               }
            }
            return;
         }
         if (G_IS_THEMED_ICON(gicon))
         {
            const gchar * const * icon_names = g_themed_icon_get_names(G_THEMED_ICON(gicon));
            if (icon_names)
            {
               for (int i = 0; icon_names[i] != nullptr; ++i)
               {
                  if (*icon_names[i]) names.emplace_back(icon_names[i]);
               }
            }
         }
      }

   } // namespace


   ::string resolve_file_icon_path(const ::scoped_string & scopedstrPath, ::i32 iSize)
   {
      if (scopedstrPath.is_empty())
         return {};

      std::string strPath(scopedstrPath.begin(), scopedstrPath.end());
      int size = iSize > 0 ? iSize : 48;

      std::vector<std::string> iconNames;
      std::string directFilePath;

      struct stat st = {};
      bool bExists = (::stat(strPath.c_str(), &st) == 0);
      bool bIsDir = bExists && S_ISDIR(st.st_mode);

      if (bExists)
      {
         GFile * gfile = g_file_new_for_path(strPath.c_str());
         if (gfile)
         {
            GFileInfo * info = g_file_query_info(
               gfile,
               G_FILE_ATTRIBUTE_STANDARD_ICON "," G_FILE_ATTRIBUTE_STANDARD_CONTENT_TYPE,
               G_FILE_QUERY_INFO_NONE,
               nullptr,
               nullptr);
            if (info)
            {
               GIcon * gicon = g_file_info_get_icon(info);
               collect_gicon_names(gicon, iconNames, directFilePath);
               g_object_unref(info);
            }
            g_object_unref(gfile);
         }
      }

      if (!directFilePath.empty())
      {
         return ::string(directFilePath.c_str());
      }

      if (iconNames.empty())
      {
         if (bIsDir)
         {
            iconNames.emplace_back("folder");
            iconNames.emplace_back("inode-directory");
         }
         else
         {
            gboolean uncertain = FALSE;
            char * content_type = g_content_type_guess(strPath.c_str(), nullptr, 0, &uncertain);
            if (content_type)
            {
               GIcon * gicon = g_content_type_get_icon(content_type);
               if (gicon)
               {
                  collect_gicon_names(gicon, iconNames, directFilePath);
                  g_object_unref(gicon);
               }
               g_free(content_type);
            }
            if (!directFilePath.empty())
            {
               return ::string(directFilePath.c_str());
            }
         }
      }

      if (bIsDir)
      {
         iconNames.emplace_back("folder");
         iconNames.emplace_back("inode-directory");
      }
      else
      {
         iconNames.emplace_back("text-x-generic");
         iconNames.emplace_back("application-octet-stream");
      }

      std::string resolved = lookup_icon_in_themes(iconNames, size);
      return resolved.empty() ? ::string() : ::string(resolved.c_str());
   }


} // namespace windowing_jammy
