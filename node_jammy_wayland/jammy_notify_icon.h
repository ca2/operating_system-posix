#pragma once


#include "aura/_.h"
#include "aura/user/user/notify_icon.h"
#include <gio/gio.h>
#include <atomic>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>


namespace node_jammy
{


   class notify_icon :
      virtual public ::user::notify_icon
   {
   public:


      struct menu_entry
      {
         gint32                  m_iId = 0;
         bool                    m_bSeparator = false;
         bool                    m_bSubmenu = false;
         std::string             m_strLabel;
         ::atom                  m_atomCommand;
         std::vector<gint32>     m_iaChildren;
      };


      GMainContext *                         m_pcontext = nullptr;
      GMainLoop *                            m_ploop = nullptr;
      std::thread                            m_threadDbus;
      std::mutex                             m_mutexState;
      std::atomic<bool>                      m_bClosing{false};

      GDBusConnection *                      m_pdbusconnection = nullptr;
      GDBusNodeInfo *                        m_pnodeinfoSni = nullptr;
      GDBusNodeInfo *                        m_pnodeinfoMenu = nullptr;
      guint                                  m_uWatcherId = 0;
      guint                                  m_uSniRegistrationId = 0;
      guint                                  m_uMenuRegistrationId = 0;
      bool                                   m_bNameOwned = false;
      guint32                                m_uMenuRevision = 1;

      std::string                            m_strBusName;
      std::string                            m_strSniId;
      std::string                            m_strTitle;
      std::string                            m_strIconName;
      std::string                            m_strIconThemePath;

      int                                    m_iIconWidth = 0;
      int                                    m_iIconHeight = 0;
      std::vector<unsigned char>             m_baIconArgb;

      std::unordered_map<gint32, menu_entry> m_mapMenuEntries;
      std::string                            m_strMenuDigest;


      notify_icon();
      ~notify_icon() override;


      void initialize(::particle * pparticle) override;

      void create_notify_icon(const ::atom & atom, ::user::interaction * puserinteractionNotify, ::windowing::icon * picon) override;

      void modify_icon(::windowing::icon * picon) override;

      void add_hidden_window(::user::interaction * puserinteraction) override;

      void destroy_notify_icon() override;

      bool notify_icon_step() override;

      bool _load_icon_pixmap_from_png(const ::file::path & pathIcon);
      void _prepare_icon_assets(::windowing::icon * picon);
      bool _rebuild_menu_snapshot_locked();
      gint32 _add_menu_recursive(::application_menu * pmenu, gint32 & iNextId, std::unordered_map<gint32, menu_entry> & entries, std::string & digest);
      GVariant * _build_menu_layout_variant_locked(gint32 iId, gint32 iRecursionDepth);
      GVariant * _build_item_properties_variant(const menu_entry & entry);
      bool _register_with_watcher_sync();
      void _unregister_dbus_on_thread();
      void _dispatch_command(const ::atom & atom);
      void _notify_taskbar_fallback();


   };


} // namespace node_jammy
