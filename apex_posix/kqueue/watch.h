#pragma once


#include "acme/filesystem/watcher/watch.h"
#include "acme/prototype/collection/map.h"
#include "acme/prototype/collection/string_map.h"
#include <sys/types.h>
#include <sys/event.h>
#include <sys/stat.h>
#include <sys/time.h>


namespace kqueue_watcher
{


   class watcher;


   struct vnode_entry
   {

      int            m_iFd = -1;
      ::file::path   m_pathFull;
      ::string       m_strRelative;
      bool           m_bDirectory = false;
      ino_t          m_inode = 0;
      time_t         m_mtimeSec = 0;
      long           m_mtimeNsec = 0;
      off_t          m_size = 0;

   };


   class watch :
      virtual public ::file::watch
   {
   public:


      static constexpr int MAX_WATCHED_FDS = 256;

      int                              m_iKqueueFd;
      int                              m_iRootFd;
      struct timespec                  m_timespecTimeOut;
      ::map_base < int, vnode_entry >  m_mapFdToEntry;
      ::string_map_base < vnode_entry > m_mapPathToEntry;


      watch();
      ~watch() override;


      void on_initialize_particle() override;


      bool open(const ::file::path & pathFolder, bool bRecursive) override;


      bool file_watch_step() override;


   protected:


      int _register_vnode(const ::file::path & pathFull, const ::string & strRelative, bool bDirectory, const struct stat & st);
      void _unregister_fd(int iFd);
      void _close_all();
      void _scan_directory(const ::file::path & pathDir, const ::string & strRelPrefix, bool bEmitEvents, ::array < ::file::action > & actiona);


   };


} // namespace kqueue_watcher
