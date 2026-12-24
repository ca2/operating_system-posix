#include "acme/_start.h"
#include "jammy_notify_icon.h"
#include "acme/filesystem/filesystem/directory_system.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "acme/platform/application_menu.h"
#include "acme/platform/system.h"
#include "acme/prototype/string/str.h"
#include "apex/platform/application.h"
#include "aura/user/user/interaction.h"
#include "aura/windowing/icon.h"
#include "aura/windowing/window.h"
#include <png.h>
#include <cstdio>
#include <future>
#include <unistd.h>


namespace node_jammy
{


   static std::atomic<unsigned int> g_uNotifyIconCounter{0};


   static const gchar g_szStatusNotifierItemXml[] =
      "<node>"
      "  <interface name='org.kde.StatusNotifierItem'>"
      "    <property name='Category' type='s' access='read'/>"
      "    <property name='Id' type='s' access='read'/>"
      "    <property name='Title' type='s' access='read'/>"
      "    <property name='Status' type='s' access='read'/>"
      "    <property name='WindowId' type='u' access='read'/>"
      "    <property name='IconName' type='s' access='read'/>"
      "    <property name='IconThemePath' type='s' access='read'/>"
      "    <property name='IconPixmap' type='a(iiay)' access='read'/>"
      "    <property name='OverlayIconName' type='s' access='read'/>"
      "    <property name='OverlayIconPixmap' type='a(iiay)' access='read'/>"
      "    <property name='AttentionIconName' type='s' access='read'/>"
      "    <property name='AttentionIconPixmap' type='a(iiay)' access='read'/>"
      "    <property name='AttentionMovieName' type='s' access='read'/>"
      "    <property name='ToolTip' type='(sa(iiay)ss)' access='read'/>"
      "    <property name='ItemIsMenu' type='b' access='read'/>"
      "    <property name='Menu' type='o' access='read'/>"
      "    <method name='ContextMenu'>"
      "      <arg name='x' type='i' direction='in'/>"
      "      <arg name='y' type='i' direction='in'/>"
      "    </method>"
      "    <method name='Activate'>"
      "      <arg name='x' type='i' direction='in'/>"
      "      <arg name='y' type='i' direction='in'/>"
      "    </method>"
      "    <method name='SecondaryActivate'>"
      "      <arg name='x' type='i' direction='in'/>"
      "      <arg name='y' type='i' direction='in'/>"
      "    </method>"
      "    <method name='Scroll'>"
      "      <arg name='delta' type='i' direction='in'/>"
      "      <arg name='orientation' type='s' direction='in'/>"
      "    </method>"
      "    <signal name='NewTitle'/>"
      "    <signal name='NewIcon'/>"
      "    <signal name='NewAttentionIcon'/>"
      "    <signal name='NewOverlayIcon'/>"
      "    <signal name='NewToolTip'/>"
      "    <signal name='NewStatus'>"
      "      <arg name='status' type='s'/>"
      "    </signal>"
      "  </interface>"
      "</node>";


   static const gchar g_szDBusMenuXml[] =
      "<node>"
      "  <interface name='com.canonical.dbusmenu'>"
      "    <property name='Version' type='u' access='read'/>"
      "    <property name='TextDirection' type='s' access='read'/>"
      "    <property name='Status' type='s' access='read'/>"
      "    <property name='IconThemePath' type='as' access='read'/>"
      "    <method name='GetLayout'>"
      "      <arg name='parentId' type='i' direction='in'/>"
      "      <arg name='recursionDepth' type='i' direction='in'/>"
      "      <arg name='propertyNames' type='as' direction='in'/>"
      "      <arg name='revision' type='u' direction='out'/>"
      "      <arg name='layout' type='(ia{sv}av)' direction='out'/>"
      "    </method>"
      "    <method name='GetGroupProperties'>"
      "      <arg name='ids' type='ai' direction='in'/>"
      "      <arg name='propertyNames' type='as' direction='in'/>"
      "      <arg name='properties' type='a(ia{sv})' direction='out'/>"
      "    </method>"
      "    <method name='GetProperty'>"
      "      <arg name='id' type='i' direction='in'/>"
      "      <arg name='name' type='s' direction='in'/>"
      "      <arg name='value' type='v' direction='out'/>"
      "    </method>"
      "    <method name='Event'>"
      "      <arg name='id' type='i' direction='in'/>"
      "      <arg name='eventId' type='s' direction='in'/>"
      "      <arg name='data' type='v' direction='in'/>"
      "      <arg name='timestamp' type='u' direction='in'/>"
      "    </method>"
      "    <method name='EventGroup'>"
      "      <arg name='events' type='a(isvu)' direction='in'/>"
      "      <arg name='idErrors' type='ai' direction='out'/>"
      "    </method>"
      "    <method name='AboutToShow'>"
      "      <arg name='id' type='i' direction='in'/>"
      "      <arg name='needUpdate' type='b' direction='out'/>"
      "    </method>"
      "    <method name='AboutToShowGroup'>"
      "      <arg name='ids' type='ai' direction='in'/>"
      "      <arg name='updatesNeeded' type='ai' direction='out'/>"
      "      <arg name='idErrors' type='ai' direction='out'/>"
      "    </method>"
      "    <signal name='ItemsPropertiesUpdated'>"
      "      <arg name='updatedProps' type='a(ia{sv})'/>"
      "      <arg name='removedProps' type='a(ias)'/>"
      "    </signal>"
      "    <signal name='LayoutUpdated'>"
      "      <arg name='revision' type='u'/>"
      "      <arg name='parent' type='i'/>"
      "    </signal>"
      "    <signal name='ItemActivationRequested'>"
      "      <arg name='id' type='i'/>"
      "      <arg name='timestamp' type='u'/>"
      "    </signal>"
      "  </interface>"
      "</node>";


   static GVariant * build_empty_pixmap_array()
   {
      GVariantBuilder builder;
      g_variant_builder_init(&builder, G_VARIANT_TYPE("a(iiay)"));
      return g_variant_builder_end(&builder);
   }


   static void sni_handle_method_call(
      GDBusConnection *,
      const gchar *,
      const gchar *,
      const gchar *,
      const gchar * method_name,
      GVariant *,
      GDBusMethodInvocation * invocation,
      gpointer user_data)
   {
      auto * picon = static_cast<notify_icon *>(user_data);

      if (g_strcmp0(method_name, "Activate") == 0
         || g_strcmp0(method_name, "SecondaryActivate") == 0)
      {
         picon->_dispatch_command("notify_icon_topic");
         g_dbus_method_invocation_return_value(invocation, nullptr);
         return;
      }

      if (g_strcmp0(method_name, "ContextMenu") == 0
         || g_strcmp0(method_name, "Scroll") == 0)
      {
         g_dbus_method_invocation_return_value(invocation, nullptr);
         return;
      }

      g_dbus_method_invocation_return_dbus_error(
         invocation,
         "org.freedesktop.DBus.Error.UnknownMethod",
         "Unknown method");
   }


   static GVariant * sni_handle_get_property(
      GDBusConnection *,
      const gchar *,
      const gchar *,
      const gchar *,
      const gchar * property_name,
      GError **,
      gpointer user_data)
   {
      auto * picon = static_cast<notify_icon *>(user_data);
      std::lock_guard<std::mutex> lock(picon->m_mutexState);

      if (g_strcmp0(property_name, "Category") == 0)
         return g_variant_new_string("ApplicationStatus");

      if (g_strcmp0(property_name, "Id") == 0)
         return g_variant_new_string(picon->m_strSniId.c_str());

      if (g_strcmp0(property_name, "Title") == 0)
         return g_variant_new_string(picon->m_strTitle.c_str());

      if (g_strcmp0(property_name, "Status") == 0)
         return g_variant_new_string("Active");

      if (g_strcmp0(property_name, "WindowId") == 0)
         return g_variant_new_uint32(0);

      if (g_strcmp0(property_name, "IconName") == 0)
         return g_variant_new_string(picon->m_strIconName.c_str());

      if (g_strcmp0(property_name, "IconThemePath") == 0)
         return g_variant_new_string(picon->m_strIconThemePath.c_str());

      if (g_strcmp0(property_name, "IconPixmap") == 0)
      {
         GVariantBuilder builder;
         g_variant_builder_init(&builder, G_VARIANT_TYPE("a(iiay)"));
         if (picon->m_iIconWidth > 0 && picon->m_iIconHeight > 0 && !picon->m_baIconArgb.empty())
         {
            GVariant * pbytes = g_variant_new_fixed_array(
               G_VARIANT_TYPE_BYTE,
               picon->m_baIconArgb.data(),
               picon->m_baIconArgb.size(),
               sizeof(unsigned char));
            g_variant_builder_add(&builder, "(ii@ay)", picon->m_iIconWidth, picon->m_iIconHeight, pbytes);
         }
         return g_variant_builder_end(&builder);
      }

      if (g_strcmp0(property_name, "OverlayIconName") == 0
         || g_strcmp0(property_name, "AttentionIconName") == 0
         || g_strcmp0(property_name, "AttentionMovieName") == 0)
      {
         return g_variant_new_string("");
      }

      if (g_strcmp0(property_name, "OverlayIconPixmap") == 0
         || g_strcmp0(property_name, "AttentionIconPixmap") == 0)
      {
         return build_empty_pixmap_array();
      }

      if (g_strcmp0(property_name, "ToolTip") == 0)
      {
         return g_variant_new(
            "(s@a(iiay)ss)",
            "",
            build_empty_pixmap_array(),
            picon->m_strTitle.c_str(),
            "");
      }

      if (g_strcmp0(property_name, "ItemIsMenu") == 0)
         return g_variant_new_boolean(FALSE);

      if (g_strcmp0(property_name, "Menu") == 0)
         return g_variant_new_object_path("/MenuBar");

      return nullptr;
   }


   static void menu_handle_method_call(
      GDBusConnection *,
      const gchar *,
      const gchar *,
      const gchar *,
      const gchar * method_name,
      GVariant * parameters,
      GDBusMethodInvocation * invocation,
      gpointer user_data)
   {
      auto * picon = static_cast<notify_icon *>(user_data);

      if (g_strcmp0(method_name, "GetLayout") == 0)
      {
         gint32 iParentId = 0;
         gint32 iRecursionDepth = -1;
         gchar ** ppPropertyNames = nullptr;
         g_variant_get(parameters, "(ii^as)", &iParentId, &iRecursionDepth, &ppPropertyNames);
         g_strfreev(ppPropertyNames);

         std::lock_guard<std::mutex> lock(picon->m_mutexState);
         GVariant * playout = picon->_build_menu_layout_variant_locked(iParentId, iRecursionDepth);
         g_dbus_method_invocation_return_value(
            invocation,
            g_variant_new("(u@(ia{sv}av))", picon->m_uMenuRevision, playout));
         return;
      }

      if (g_strcmp0(method_name, "GetGroupProperties") == 0)
      {
         GVariantIter * piterIds = nullptr;
         gchar ** ppPropertyNames = nullptr;
         g_variant_get(parameters, "(ai^as)", &piterIds, &ppPropertyNames);
         g_strfreev(ppPropertyNames);

         GVariantBuilder builder;
         g_variant_builder_init(&builder, G_VARIANT_TYPE("a(ia{sv})"));
         {
            std::lock_guard<std::mutex> lock(picon->m_mutexState);
            gint32 iId = 0;
            while (g_variant_iter_loop(piterIds, "i", &iId))
            {
               auto it = picon->m_mapMenuEntries.find(iId);
               if (it != picon->m_mapMenuEntries.end())
               {
                  g_variant_builder_add(&builder, "(i@a{sv})", iId, picon->_build_item_properties_variant(it->second));
               }
            }
         }
         g_variant_iter_free(piterIds);
         g_dbus_method_invocation_return_value(
            invocation,
            g_variant_new("(@a(ia{sv}))", g_variant_builder_end(&builder)));
         return;
      }

      if (g_strcmp0(method_name, "GetProperty") == 0)
      {
         gint32 iId = 0;
         const gchar * pszName = nullptr;
         g_variant_get(parameters, "(i&s)", &iId, &pszName);

         std::lock_guard<std::mutex> lock(picon->m_mutexState);
         auto it = picon->m_mapMenuEntries.find(iId);
         if (it != picon->m_mapMenuEntries.end())
         {
            if (g_strcmp0(pszName, "label") == 0)
            {
               g_dbus_method_invocation_return_value(
                  invocation,
                  g_variant_new("(v)", g_variant_new_string(it->second.m_strLabel.c_str())));
               return;
            }
            if (g_strcmp0(pszName, "type") == 0)
            {
               g_dbus_method_invocation_return_value(
                  invocation,
                  g_variant_new("(v)", g_variant_new_string(it->second.m_bSeparator ? "separator" : "standard")));
               return;
            }
            if (g_strcmp0(pszName, "visible") == 0 || g_strcmp0(pszName, "enabled") == 0)
            {
               g_dbus_method_invocation_return_value(
                  invocation,
                  g_variant_new("(v)", g_variant_new_boolean(TRUE)));
               return;
            }
         }
         g_dbus_method_invocation_return_value(
            invocation,
            g_variant_new("(v)", g_variant_new_string("")));
         return;
      }

      if (g_strcmp0(method_name, "Event") == 0)
      {
         gint32 iId = 0;
         const gchar * pszEventId = nullptr;
         GVariant * pdata = nullptr;
         guint32 uTimestamp = 0;
         g_variant_get(parameters, "(i&svu)", &iId, &pszEventId, &pdata, &uTimestamp);
         if (pdata) g_variant_unref(pdata);

         ::atom atomCommand;
         if (g_strcmp0(pszEventId, "clicked") == 0)
         {
            std::lock_guard<std::mutex> lock(picon->m_mutexState);
            auto it = picon->m_mapMenuEntries.find(iId);
            if (it != picon->m_mapMenuEntries.end() && !it->second.m_bSeparator && !it->second.m_bSubmenu)
            {
               atomCommand = it->second.m_atomCommand;
            }
         }
         if (!atomCommand.is_empty())
         {
            picon->_dispatch_command(atomCommand);
         }
         g_dbus_method_invocation_return_value(invocation, nullptr);
         return;
      }

      if (g_strcmp0(method_name, "EventGroup") == 0)
      {
         GVariantIter * piter = nullptr;
         g_variant_get(parameters, "(a(isvu))", &piter);
         std::vector<::atom> commands;
         gint32 iId = 0;
         const gchar * pszEventId = nullptr;
         GVariant * pdata = nullptr;
         guint32 uTimestamp = 0;
         {
            std::lock_guard<std::mutex> lock(picon->m_mutexState);
            while (g_variant_iter_loop(piter, "(i&svu)", &iId, &pszEventId, &pdata, &uTimestamp))
            {
               if (g_strcmp0(pszEventId, "clicked") == 0)
               {
                  auto it = picon->m_mapMenuEntries.find(iId);
                  if (it != picon->m_mapMenuEntries.end() && !it->second.m_bSeparator && !it->second.m_bSubmenu)
                  {
                     commands.push_back(it->second.m_atomCommand);
                  }
               }
            }
         }
         g_variant_iter_free(piter);
         for (const auto & atomCommand : commands)
         {
            picon->_dispatch_command(atomCommand);
         }
         GVariantBuilder builderErrors;
         g_variant_builder_init(&builderErrors, G_VARIANT_TYPE("ai"));
         g_dbus_method_invocation_return_value(
            invocation,
            g_variant_new("(@ai)", g_variant_builder_end(&builderErrors)));
         return;
      }

      if (g_strcmp0(method_name, "AboutToShow") == 0)
      {
         gint32 iId = 0;
         g_variant_get(parameters, "(i)", &iId);
         g_dbus_method_invocation_return_value(invocation, g_variant_new("(b)", FALSE));
         return;
      }

      if (g_strcmp0(method_name, "AboutToShowGroup") == 0)
      {
         GVariantBuilder builderUpdates;
         GVariantBuilder builderErrors;
         g_variant_builder_init(&builderUpdates, G_VARIANT_TYPE("ai"));
         g_variant_builder_init(&builderErrors, G_VARIANT_TYPE("ai"));
         g_dbus_method_invocation_return_value(
            invocation,
            g_variant_new("(@ai@ai)", g_variant_builder_end(&builderUpdates), g_variant_builder_end(&builderErrors)));
         return;
      }

      g_dbus_method_invocation_return_dbus_error(
         invocation,
         "org.freedesktop.DBus.Error.UnknownMethod",
         "Unknown method");
   }


   static GVariant * menu_handle_get_property(
      GDBusConnection *,
      const gchar *,
      const gchar *,
      const gchar *,
      const gchar * property_name,
      GError **,
      gpointer user_data)
   {
      auto * picon = static_cast<notify_icon *>(user_data);

      if (g_strcmp0(property_name, "Version") == 0)
         return g_variant_new_uint32(3);

      if (g_strcmp0(property_name, "TextDirection") == 0)
         return g_variant_new_string("ltr");

      if (g_strcmp0(property_name, "Status") == 0)
         return g_variant_new_string("normal");

      if (g_strcmp0(property_name, "IconThemePath") == 0)
      {
         std::lock_guard<std::mutex> lock(picon->m_mutexState);
         GVariantBuilder builder;
         g_variant_builder_init(&builder, G_VARIANT_TYPE("as"));
         if (!picon->m_strIconThemePath.empty())
         {
            g_variant_builder_add(&builder, "s", picon->m_strIconThemePath.c_str());
         }
         return g_variant_builder_end(&builder);
      }

      return nullptr;
   }


   static const GDBusInterfaceVTable g_sniVTable =
   {
      sni_handle_method_call,
      sni_handle_get_property,
      nullptr
   };


   static const GDBusInterfaceVTable g_menuVTable =
   {
      menu_handle_method_call,
      menu_handle_get_property,
      nullptr
   };


   static void on_watcher_appeared(GDBusConnection *, const gchar *, const gchar *, gpointer user_data)
   {
      auto * picon = static_cast<notify_icon *>(user_data);
      if (!picon->m_bClosing)
      {
         picon->_register_with_watcher_sync();
      }
   }


   static void on_watcher_vanished(GDBusConnection *, const gchar *, gpointer user_data)
   {
      auto * picon = static_cast<notify_icon *>(user_data);
      if (!picon->m_bClosing)
      {
         picon->_notify_taskbar_fallback();
      }
   }


   notify_icon::notify_icon()
   {
      m_bCreated = false;
   }


   notify_icon::~notify_icon()
   {
      destroy_notify_icon();
   }


   void notify_icon::initialize(::particle * pparticle)
   {
      ::user::notify_icon::initialize(pparticle);
   }


   bool notify_icon::_load_icon_pixmap_from_png(const ::file::path & pathIcon)
   {
      FILE * fp = std::fopen(pathIcon.c_str(), "rb");
      if (!fp) return false;

      png_structp png = png_create_read_struct(PNG_LIBPNG_VER_STRING, nullptr, nullptr, nullptr);
      if (!png)
      {
         std::fclose(fp);
         return false;
      }

      png_infop info = png_create_info_struct(png);
      if (!info)
      {
         png_destroy_read_struct(&png, nullptr, nullptr);
         std::fclose(fp);
         return false;
      }

      if (setjmp(png_jmpbuf(png)))
      {
         png_destroy_read_struct(&png, &info, nullptr);
         std::fclose(fp);
         return false;
      }

      png_init_io(png, fp);
      png_read_info(png, info);

      png_uint_32 width = png_get_image_width(png, info);
      png_uint_32 height = png_get_image_height(png, info);
      png_byte color_type = png_get_color_type(png, info);
      png_byte bit_depth = png_get_bit_depth(png, info);

      if (width == 0 || height == 0 || width > 1024 || height > 1024)
      {
         png_destroy_read_struct(&png, &info, nullptr);
         std::fclose(fp);
         return false;
      }

      if (bit_depth == 16) png_set_strip_16(png);
      if (color_type == PNG_COLOR_TYPE_PALETTE) png_set_palette_to_rgb(png);
      if (color_type == PNG_COLOR_TYPE_GRAY && bit_depth < 8) png_set_expand_gray_1_2_4_to_8(png);
      if (png_get_valid(png, info, PNG_INFO_tRNS)) png_set_tRNS_to_alpha(png);
      if (color_type == PNG_COLOR_TYPE_RGB || color_type == PNG_COLOR_TYPE_GRAY || color_type == PNG_COLOR_TYPE_PALETTE)
         png_set_filler(png, 0xFF, PNG_FILLER_AFTER);
      if (color_type == PNG_COLOR_TYPE_GRAY || color_type == PNG_COLOR_TYPE_GRAY_ALPHA)
         png_set_gray_to_rgb(png);

      png_read_update_info(png, info);

      std::vector<unsigned char> rgba(static_cast<size_t>(width) * static_cast<size_t>(height) * 4);
      std::vector<png_bytep> rows(height);
      for (png_uint_32 y = 0; y < height; ++y)
      {
         rows[y] = rgba.data() + static_cast<size_t>(y) * static_cast<size_t>(width) * 4;
      }

      png_read_image(png, rows.data());
      png_read_end(png, nullptr);
      png_destroy_read_struct(&png, &info, nullptr);
      std::fclose(fp);

      std::vector<unsigned char> argb(rgba.size());
      for (size_t i = 0; i < rgba.size(); i += 4)
      {
         // StatusNotifierItem IconPixmap uses ARGB32 in network byte order (A, R, G, B).
         argb[i + 0] = rgba[i + 3];
         argb[i + 1] = rgba[i + 0];
         argb[i + 2] = rgba[i + 1];
         argb[i + 3] = rgba[i + 2];
      }

      std::lock_guard<std::mutex> lock(m_mutexState);
      m_iIconWidth = static_cast<int>(width);
      m_iIconHeight = static_cast<int>(height);
      m_baIconArgb = std::move(argb);
      return true;
   }


   void notify_icon::_prepare_icon_assets(::windowing::icon * picon)
   {
      string strAppId = picon ? picon->get_tray_icon_name() : get_app()->m_strAppId;
      if (strAppId.is_empty())
      {
         strAppId = get_app()->m_strAppId;
      }

      string strId(strAppId);
      string strMatterRoot = ::str::token(strId, "/");
      if (strMatterRoot.is_empty())
      {
         strMatterRoot = "app";
      }

      auto pSlash = strAppId.find('/');
      string strAppName = pSlash ? string(strAppId.substr(pSlash + 1)) : strAppId;

      ::file::path pathFolder = directory_system()->roaming() / strMatterRoot / "matter/icon/128";
      ::file::path pathRoamingIcon = pathFolder / (strAppName + ".png");

      const char * candidates[] = {
         "matter://main/icon-128.png",
         "matter://main/icon-256.png",
         "matter://main/icon.png",
      };

      bool bCopied = false;
      for (const char * pszCandidate : candidates)
      {
         try
         {
            get_app()->file()->copy(pathRoamingIcon, pszCandidate);
            bCopied = true;
            break;
         }
         catch (...)
         {
         }
      }

      std::string strTitle = get_app()->application_title().c_str();
      if (strTitle.empty())
      {
         strTitle = strAppName.c_str();
      }

      {
         std::lock_guard<std::mutex> lock(m_mutexState);
         m_strSniId = strAppId.c_str();
         m_strTitle = std::move(strTitle);
         m_strIconName = strAppName.c_str();
         m_strIconThemePath = pathFolder.c_str();
      }

      if (bCopied || !pathRoamingIcon.is_empty())
      {
         _load_icon_pixmap_from_png(pathRoamingIcon);
      }
   }


   gint32 notify_icon::_add_menu_recursive(
      ::application_menu * pmenu,
      gint32 & iNextId,
      std::unordered_map<gint32, menu_entry> & entries,
      std::string & digest)
   {
      gint32 iMyId = iNextId++;

      menu_entry entry;
      entry.m_iId = iMyId;

      if (iMyId == 0)
      {
         entry.m_bSubmenu = true;
      }
      else if (pmenu->is_separator())
      {
         entry.m_bSeparator = true;
         digest += "|sep";
      }
      else
      {
         entry.m_strLabel = pmenu->m_strName.c_str();
         entry.m_bSubmenu = pmenu->is_popup();
         entry.m_atomCommand = pmenu->m_atomMenu;
         digest += "|item:";
         digest += entry.m_strLabel;
      }

      if (iMyId == 0 || entry.m_bSubmenu)
      {
         auto iCount = pmenu->get_count();
         for (::collection::index i = 0; i < iCount; i++)
         {
            auto pchild = pmenu->element_at(i);
            if (pchild)
            {
               gint32 iChildId = _add_menu_recursive(pchild, iNextId, entries, digest);
               entry.m_iaChildren.push_back(iChildId);
            }
         }
      }

      entries[iMyId] = std::move(entry);
      return iMyId;
   }


   bool notify_icon::_rebuild_menu_snapshot_locked()
   {
      std::unordered_map<gint32, menu_entry> entries;
      std::string digest;

      auto pmenu = this->menu();
      if (!pmenu)
      {
         menu_entry root;
         root.m_iId = 0;
         root.m_bSubmenu = true;
         entries[0] = std::move(root);
      }
      else
      {
         gint32 iNextId = 0;
         _add_menu_recursive(pmenu, iNextId, entries, digest);
      }

      bool bChanged = (digest != m_strMenuDigest) || m_mapMenuEntries.empty();
      m_mapMenuEntries = std::move(entries);
      m_strMenuDigest = std::move(digest);
      return bChanged;
   }


   GVariant * notify_icon::_build_item_properties_variant(const menu_entry & entry)
   {
      GVariantBuilder builder;
      g_variant_builder_init(&builder, G_VARIANT_TYPE("a{sv}"));

      if (entry.m_iId == 0)
      {
         g_variant_builder_add(&builder, "{sv}", "children-display", g_variant_new_string("submenu"));
         return g_variant_builder_end(&builder);
      }

      if (entry.m_bSeparator)
      {
         g_variant_builder_add(&builder, "{sv}", "type", g_variant_new_string("separator"));
         g_variant_builder_add(&builder, "{sv}", "visible", g_variant_new_boolean(TRUE));
      }
      else
      {
         g_variant_builder_add(&builder, "{sv}", "label", g_variant_new_string(entry.m_strLabel.c_str()));
         g_variant_builder_add(&builder, "{sv}", "enabled", g_variant_new_boolean(TRUE));
         g_variant_builder_add(&builder, "{sv}", "visible", g_variant_new_boolean(TRUE));
         if (entry.m_bSubmenu)
         {
            g_variant_builder_add(&builder, "{sv}", "children-display", g_variant_new_string("submenu"));
         }
      }

      return g_variant_builder_end(&builder);
   }


   GVariant * notify_icon::_build_menu_layout_variant_locked(gint32 iId, gint32 iRecursionDepth)
   {
      auto it = m_mapMenuEntries.find(iId);

      GVariantBuilder builderChildren;
      g_variant_builder_init(&builderChildren, G_VARIANT_TYPE("av"));

      if (it == m_mapMenuEntries.end())
      {
         GVariantBuilder builderEmptyProps;
         g_variant_builder_init(&builderEmptyProps, G_VARIANT_TYPE("a{sv}"));
         return g_variant_new("(i@a{sv}@av)", iId, g_variant_builder_end(&builderEmptyProps), g_variant_builder_end(&builderChildren));
      }

      const auto & entry = it->second;

      if (iRecursionDepth != 0)
      {
         gint32 iChildDepth = (iRecursionDepth > 0) ? (iRecursionDepth - 1) : -1;
         for (gint32 iChildId : entry.m_iaChildren)
         {
            GVariant * pchild = _build_menu_layout_variant_locked(iChildId, iChildDepth);
            g_variant_builder_add(&builderChildren, "v", pchild);
         }
      }

      return g_variant_new("(i@a{sv}@av)", entry.m_iId, _build_item_properties_variant(entry), g_variant_builder_end(&builderChildren));
   }


   bool notify_icon::_register_with_watcher_sync()
   {
      if (!m_pdbusconnection || m_strBusName.empty())
      {
         return false;
      }

      GError * perror = nullptr;
      GVariant * phost = g_dbus_connection_call_sync(
         m_pdbusconnection,
         "org.kde.StatusNotifierWatcher",
         "/StatusNotifierWatcher",
         "org.freedesktop.DBus.Properties",
         "Get",
         g_variant_new("(ss)", "org.kde.StatusNotifierWatcher", "IsStatusNotifierHostRegistered"),
         G_VARIANT_TYPE("(v)"),
         G_DBUS_CALL_FLAGS_NO_AUTO_START,
         1500,
         nullptr,
         &perror);

      if (perror)
      {
         warning() << "node_jammy::notify_icon: StatusNotifierWatcher unavailable: " << perror->message;
         g_error_free(perror);
         perror = nullptr;
      }

      bool bHasHost = false;
      if (phost)
      {
         GVariant * pinner = nullptr;
         g_variant_get(phost, "(v)", &pinner);
         if (pinner)
         {
            if (g_variant_is_of_type(pinner, G_VARIANT_TYPE_BOOLEAN))
            {
               bHasHost = g_variant_get_boolean(pinner) != FALSE;
            }
            g_variant_unref(pinner);
         }
         g_variant_unref(phost);
      }

      if (!bHasHost)
      {
         warning() << "node_jammy::notify_icon: no StatusNotifierHost registered on this desktop; falling back to taskbar";
         return false;
      }

      GVariant * preg = g_dbus_connection_call_sync(
         m_pdbusconnection,
         "org.kde.StatusNotifierWatcher",
         "/StatusNotifierWatcher",
         "org.kde.StatusNotifierWatcher",
         "RegisterStatusNotifierItem",
         g_variant_new("(s)", m_strBusName.c_str()),
         nullptr,
         G_DBUS_CALL_FLAGS_NO_AUTO_START,
         2000,
         nullptr,
         &perror);

      if (perror)
      {
         warning() << "node_jammy::notify_icon: RegisterStatusNotifierItem failed: " << perror->message;
         g_error_free(perror);
         return false;
      }

      if (preg)
      {
         g_variant_unref(preg);
      }

      return true;
   }


   void notify_icon::_unregister_dbus_on_thread()
   {
      if (m_uWatcherId)
      {
         g_bus_unwatch_name(m_uWatcherId);
         m_uWatcherId = 0;
      }

      if (m_pdbusconnection)
      {
         if (m_uSniRegistrationId)
         {
            g_dbus_connection_unregister_object(m_pdbusconnection, m_uSniRegistrationId);
            m_uSniRegistrationId = 0;
         }

         if (m_uMenuRegistrationId)
         {
            g_dbus_connection_unregister_object(m_pdbusconnection, m_uMenuRegistrationId);
            m_uMenuRegistrationId = 0;
         }

         if (m_bNameOwned && !m_strBusName.empty())
         {
            GVariant * prel = g_dbus_connection_call_sync(
               m_pdbusconnection,
               "org.freedesktop.DBus",
               "/org/freedesktop/DBus",
               "org.freedesktop.DBus",
               "ReleaseName",
               g_variant_new("(s)", m_strBusName.c_str()),
               nullptr,
               G_DBUS_CALL_FLAGS_NONE,
               500,
               nullptr,
               nullptr);
            if (prel) g_variant_unref(prel);
            m_bNameOwned = false;
         }
      }

      if (m_pnodeinfoSni)
      {
         g_dbus_node_info_unref(m_pnodeinfoSni);
         m_pnodeinfoSni = nullptr;
      }

      if (m_pnodeinfoMenu)
      {
         g_dbus_node_info_unref(m_pnodeinfoMenu);
         m_pnodeinfoMenu = nullptr;
      }

      if (m_pdbusconnection)
      {
         g_object_unref(m_pdbusconnection);
         m_pdbusconnection = nullptr;
      }
   }


   void notify_icon::_dispatch_command(const ::atom & atom)
   {
      if (atom.is_empty() || m_bClosing) return;

      ::pointer<notify_icon> hold(this);
      auto atomCopy = atom;
      auto pinteraction = m_puserinteractionNotify;

      auto runCommand = [hold, atomCopy]()
      {
         if (hold->m_bClosing) return;
         if (!hold->handle_command(atomCopy, nullptr))
         {
            if (auto papp = hold->get_app())
            {
               papp->handle_command(atomCopy, nullptr);
            }
         }
      };

      if (pinteraction)
      {
         pinteraction->post(runCommand);
      }
      else
      {
         runCommand();
      }
   }


   void notify_icon::_notify_taskbar_fallback()
   {
      auto pinteraction = m_puserinteractionNotify;
      if (!pinteraction) return;
      pinteraction->post([pinteraction]()
      {
         if (auto pwin = pinteraction->window())
         {
            pwin->show_task(true);
         }
         if (!pinteraction->is_window_visible())
         {
            pinteraction->display(e_display_normal);
            pinteraction->set_need_redraw();
            pinteraction->post_redraw();
         }
      });
   }


   void notify_icon::create_notify_icon(const ::atom & atom, ::user::interaction * puserinteractionNotify, ::windowing::icon * picon)
   {
      if (m_bCreated)
      {
         return;
      }

      information() << "node_jammy::notify_icon::create_notify_icon";

      m_bClosing = false;
      m_strId = atom;
      id() = atom;
      m_piconCurrent = picon;
      m_puserinteractionNotify = puserinteractionNotify;

      _prepare_icon_assets(picon);

      {
         std::lock_guard<std::mutex> lock(m_mutexState);
         _rebuild_menu_snapshot_locked();
      }

      unsigned int uCounter = ++g_uNotifyIconCounter;
      m_strBusName = "org.kde.StatusNotifierItem-" + std::to_string(static_cast<long>(getpid())) + "-" + std::to_string(uCounter);

      std::promise<bool> promiseReady;
      auto futureReady = promiseReady.get_future();

      m_threadDbus = std::thread([this, promise = std::move(promiseReady)]() mutable
      {
         m_pcontext = g_main_context_new();
         g_main_context_push_thread_default(m_pcontext);
         m_ploop = g_main_loop_new(m_pcontext, FALSE);

         bool bOk = false;
         GError * perror = nullptr;

         m_pdbusconnection = g_bus_get_sync(G_BUS_TYPE_SESSION, nullptr, &perror);
         if (perror)
         {
            warning() << "node_jammy::notify_icon: failed to connect to session bus: " << perror->message;
            g_error_free(perror);
            perror = nullptr;
         }

         if (m_pdbusconnection)
         {
            m_pnodeinfoSni = g_dbus_node_info_new_for_xml(g_szStatusNotifierItemXml, &perror);
            if (perror) { g_error_free(perror); perror = nullptr; }

            m_pnodeinfoMenu = g_dbus_node_info_new_for_xml(g_szDBusMenuXml, &perror);
            if (perror) { g_error_free(perror); perror = nullptr; }

            if (m_pnodeinfoSni && m_pnodeinfoMenu)
            {
               m_uSniRegistrationId = g_dbus_connection_register_object(
                  m_pdbusconnection,
                  "/StatusNotifierItem",
                  m_pnodeinfoSni->interfaces[0],
                  &g_sniVTable,
                  this,
                  nullptr,
                  &perror);
               if (perror) { g_error_free(perror); perror = nullptr; }

               m_uMenuRegistrationId = g_dbus_connection_register_object(
                  m_pdbusconnection,
                  "/MenuBar",
                  m_pnodeinfoMenu->interfaces[0],
                  &g_menuVTable,
                  this,
                  nullptr,
                  &perror);
               if (perror) { g_error_free(perror); perror = nullptr; }

               if (m_uSniRegistrationId && m_uMenuRegistrationId)
               {
                  GVariant * preq = g_dbus_connection_call_sync(
                     m_pdbusconnection,
                     "org.freedesktop.DBus",
                     "/org/freedesktop/DBus",
                     "org.freedesktop.DBus",
                     "RequestName",
                     g_variant_new("(su)", m_strBusName.c_str(), 0u),
                     G_VARIANT_TYPE("(u)"),
                     G_DBUS_CALL_FLAGS_NONE,
                     1500,
                     nullptr,
                     &perror);
                  if (perror)
                  {
                     warning() << "node_jammy::notify_icon: RequestName failed: " << perror->message;
                     g_error_free(perror);
                     perror = nullptr;
                  }
                  if (preq)
                  {
                     guint32 uReply = 0;
                     g_variant_get(preq, "(u)", &uReply);
                     g_variant_unref(preq);
                     m_bNameOwned = (uReply == 1 || uReply == 4);
                  }

                  if (m_bNameOwned && _register_with_watcher_sync())
                  {
                     m_uWatcherId = g_bus_watch_name_on_connection(
                        m_pdbusconnection,
                        "org.kde.StatusNotifierWatcher",
                        G_BUS_NAME_WATCHER_FLAGS_NONE,
                        on_watcher_appeared,
                        on_watcher_vanished,
                        this,
                        nullptr);
                     bOk = true;
                  }
               }
            }
         }

         if (!bOk)
         {
            _unregister_dbus_on_thread();
            promise.set_value(false);
         }
         else
         {
            promise.set_value(true);
            g_main_loop_run(m_ploop);
            _unregister_dbus_on_thread();
         }

         g_main_loop_unref(m_ploop);
         m_ploop = nullptr;
         g_main_context_pop_thread_default(m_pcontext);
         g_main_context_unref(m_pcontext);
         m_pcontext = nullptr;
      });

      bool bRegistered = futureReady.get();
      if (!bRegistered)
      {
         if (m_threadDbus.joinable()) m_threadDbus.join();
         throw ::exception(error_failed, "Failed to register StatusNotifierItem (no tray host available)");
      }

      m_bCreated = true;
   }


   void notify_icon::modify_icon(::windowing::icon * picon)
   {
      if (!m_bCreated)
      {
         throw ::exception(error_wrong_state);
      }

      m_piconCurrent = picon;
      _prepare_icon_assets(picon);

      if (m_pcontext && !m_bClosing)
      {
         g_main_context_invoke(m_pcontext, [](gpointer data) -> gboolean
         {
            auto * self = static_cast<notify_icon *>(data);
            if (!self->m_bClosing && self->m_pdbusconnection)
            {
               g_dbus_connection_emit_signal(
                  self->m_pdbusconnection,
                  nullptr,
                  "/StatusNotifierItem",
                  "org.kde.StatusNotifierItem",
                  "NewIcon",
                  nullptr,
                  nullptr);
            }
            return G_SOURCE_REMOVE;
         }, this);
      }
   }


   void notify_icon::add_hidden_window(::user::interaction * puserinteraction)
   {
      ::user::notify_icon::add_hidden_window(puserinteraction);
   }


   void notify_icon::destroy_notify_icon()
   {
      m_bClosing = true;
      m_bCreated = false;

      if (m_threadDbus.joinable())
      {
         if (m_pcontext)
         {
            g_main_context_invoke(m_pcontext, [](gpointer data) -> gboolean
            {
               auto * self = static_cast<notify_icon *>(data);
               if (self->m_ploop)
               {
                  g_main_loop_quit(self->m_ploop);
               }
               return G_SOURCE_REMOVE;
            }, this);
         }
         m_threadDbus.join();
      }
   }


   bool notify_icon::notify_icon_step()
   {
      if (!m_bCreated || m_bClosing)
      {
         return false;
      }

      bool bChanged = false;
      guint32 uRevision = 0;
      {
         std::lock_guard<std::mutex> lock(m_mutexState);
         bChanged = _rebuild_menu_snapshot_locked();
         if (bChanged)
         {
            uRevision = ++m_uMenuRevision;
         }
      }

      if (bChanged && m_pcontext && !m_bClosing)
      {
         struct emit_data { notify_icon * self; guint32 rev; };
         auto * pdata = new emit_data{this, uRevision};
         g_main_context_invoke(m_pcontext, [](gpointer data) -> gboolean
         {
            auto * p = static_cast<emit_data *>(data);
            if (!p->self->m_bClosing && p->self->m_pdbusconnection)
            {
               g_dbus_connection_emit_signal(
                  p->self->m_pdbusconnection,
                  nullptr,
                  "/MenuBar",
                  "com.canonical.dbusmenu",
                  "LayoutUpdated",
                  g_variant_new("(ui)", p->rev, 0),
                  nullptr);
            }
            delete p;
            return G_SOURCE_REMOVE;
         }, pdata);
      }

      return true;
   }


} // namespace node_jammy
