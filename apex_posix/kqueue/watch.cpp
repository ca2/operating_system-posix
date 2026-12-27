#include "platform.h"
#include "watch.h"
#include "watcher.h"
#include "acme/filesystem/watcher/action.h"
#include "acme/operating_system/shared_posix/c_errno.h"
#include "acme/parallelization/synchronous_lock.h"
#include <sys/stat.h>
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>


namespace kqueue_watcher
{


   namespace
   {

      inline long stat_mtime_nsec(const struct stat & st)
      {
#if defined(__APPLE__)
         return st.st_mtimespec.tv_nsec;
#elif defined(__BSD__) || defined(__FreeBSD__) || defined(__NetBSD__) || defined(__OpenBSD__) || defined(__DragonFly__)
         return st.st_mtim.tv_nsec;
#else
         return st.st_mtim.tv_nsec;
#endif
      }

      inline time_t stat_mtime_sec(const struct stat & st)
      {
#if defined(__APPLE__)
         return st.st_mtimespec.tv_sec;
#else
         return st.st_mtim.tv_sec;
#endif
      }

      inline int open_vnode_fd(const char * pszPath)
      {
         int iFlags = O_RDONLY | O_NONBLOCK;
#ifdef O_CLOEXEC
         iFlags |= O_CLOEXEC;
#endif
         int iFd = ::open(pszPath, iFlags);
#ifndef O_CLOEXEC
         if (iFd >= 0)
         {
            ::fcntl(iFd, F_SETFD, FD_CLOEXEC);
         }
#endif
         return iFd;
      }

   } // namespace


   watch::watch()
   {

      m_iKqueueFd = -1;
      m_iRootFd = -1;
      m_timespecTimeOut.tv_sec = 0;
      m_timespecTimeOut.tv_nsec = 100000000L; // 100 ms

   }


   watch::~watch()
   {

      _close_all();

      if (m_iKqueueFd >= 0)
      {

         ::close(m_iKqueueFd);
         m_iKqueueFd = -1;

      }

   }


   void watch::on_initialize_particle()
   {

      m_iKqueueFd = ::kqueue();

      if (m_iKqueueFd < 0)
      {

         auto cerrno = c_errno();

         errorf("Error: kqueue() failed: %s (%d)", cerrno.get_error_description().c_str(), cerrno.m_iErrNo);

      }
      else
      {

         ::fcntl(m_iKqueueFd, F_SETFD, FD_CLOEXEC);

      }

   }


   void watch::_close_all()
   {

      for (auto & pair : m_mapFdToEntry)
      {

         if (pair.element1() >= 0)
         {

            ::close(pair.element1());

         }

      }

      m_mapFdToEntry.erase_all();
      m_mapPathToEntry.erase_all();
      m_iRootFd = -1;

   }


   void watch::_unregister_fd(int iFd)
   {

      if (iFd < 0)
      {

         return;

      }

      if (m_iKqueueFd >= 0)
      {

         struct kevent kev;
         EV_SET(&kev, static_cast < uintptr_t >(iFd), EVFILT_VNODE, EV_DELETE, 0, 0, 0);
         ::kevent(m_iKqueueFd, &kev, 1, nullptr, 0, nullptr);

      }

      ::close(iFd);
      m_mapFdToEntry.erase(iFd);

      if (iFd == m_iRootFd)
      {

         m_iRootFd = -1;

      }

   }


   int watch::_register_vnode(const ::file::path & pathFull, const ::string & strRelative, bool bDirectory, const struct stat & st)
   {

      if (m_iKqueueFd < 0)
      {

         return -1;

      }

      // Cap total open descriptors per watch to avoid exhausting RLIMIT_NOFILE on large directories.
      // Always allow directories (needed for create/delete/rename detection) up to a generous limit.
      if (!bDirectory && m_mapFdToEntry.get_count() >= MAX_WATCHED_FDS)
      {

         return -1;

      }

      int iFd = open_vnode_fd(pathFull.c_str());

      if (iFd < 0)
      {

         return -1;

      }

      unsigned int uFlags = NOTE_DELETE | NOTE_WRITE | NOTE_EXTEND | NOTE_ATTRIB | NOTE_LINK | NOTE_RENAME | NOTE_REVOKE;

      struct kevent kev;
      EV_SET(&kev, static_cast < uintptr_t >(iFd), EVFILT_VNODE, EV_ADD | EV_CLEAR, uFlags, 0, 0);

      if (::kevent(m_iKqueueFd, &kev, 1, nullptr, 0, nullptr) < 0)
      {

         ::close(iFd);
         return -1;

      }

      vnode_entry entry;
      entry.m_iFd = iFd;
      entry.m_pathFull = pathFull;
      entry.m_strRelative = strRelative;
      entry.m_bDirectory = bDirectory;
      entry.m_inode = st.st_ino;
      entry.m_mtimeSec = stat_mtime_sec(st);
      entry.m_mtimeNsec = stat_mtime_nsec(st);
      entry.m_size = st.st_size;

      m_mapFdToEntry[iFd] = entry;
      m_mapPathToEntry[strRelative] = entry;

      return iFd;

   }


   void watch::_scan_directory(const ::file::path & pathDir, const ::string & strRelPrefix, bool bEmitEvents, ::array < ::file::action > & actiona)
   {

      DIR * pdir = ::opendir(pathDir.c_str());

      if (!pdir)
      {

         return;

      }

      ::string_map_base < vnode_entry > mapCurrent;

      struct dirent * pent = nullptr;

      while ((pent = ::readdir(pdir)) != nullptr)
      {

         if (::strcmp(pent->d_name, ".") == 0 || ::strcmp(pent->d_name, "..") == 0)
         {

            continue;

         }

         ::string strName(pent->d_name);
         ::string strRel = strRelPrefix.is_empty() ? strName : (strRelPrefix + "/" + strName);
         ::file::path pathChild = pathDir / strName;

         struct stat st;
         if (::lstat(pathChild.c_str(), &st) != 0)
         {

            continue;

         }

         bool bIsDir = S_ISDIR(st.st_mode);

         vnode_entry entry;
         entry.m_iFd = -1;
         entry.m_pathFull = pathChild;
         entry.m_strRelative = strRel;
         entry.m_bDirectory = bIsDir;
         entry.m_inode = st.st_ino;
         entry.m_mtimeSec = stat_mtime_sec(st);
         entry.m_mtimeNsec = stat_mtime_nsec(st);
         entry.m_size = st.st_size;

         mapCurrent[strRel] = entry;

      }

      ::closedir(pdir);

      // Detect deletions in this directory level
      ::string_array straDeleted;

      for (auto & pair : m_mapPathToEntry)
      {

         const ::string & strRel = pair.element1();

         if (strRel.is_empty())
         {

            continue;

         }

         // Only check entries directly under strRelPrefix
         bool bDirectChild = false;
         if (strRelPrefix.is_empty())
         {

            bDirectChild = !strRel.contains('/');

         }
         else
         {

            ::string strExpectedPrefix = strRelPrefix + "/";
            if (strRel.begins(strExpectedPrefix))
            {

               ::string strRest = strRel.substr(strExpectedPrefix.length());
               bDirectChild = !strRest.contains('/');

            }

         }

         if (bDirectChild && !mapCurrent.contains(strRel))
         {

            straDeleted.add(strRel);

         }

      }

      for (auto & strRel : straDeleted)
      {

         auto & oldEntry = m_mapPathToEntry[strRel];

         if (oldEntry.m_iFd >= 0)
         {

            _unregister_fd(oldEntry.m_iFd);

         }

         m_mapPathToEntry.erase(strRel);

         if (bEmitEvents)
         {

            ::file::action a;
            a.m_pfilewatch = this;
            a.m_pathFolder = m_pathFolder;
            a.m_pathFile = strRel;
            a.m_eaction = ::file::e_action_delete;
            actiona.add(a);

         }

      }

      // Detect additions and modifications
      for (auto & pair : mapCurrent)
      {

         const ::string & strRel = pair.element1();
         vnode_entry & cur = pair.element2();

         if (!m_mapPathToEntry.contains(strRel))
         {

            struct stat st;
            if (::lstat(cur.m_pathFull.c_str(), &st) == 0)
            {

               if (cur.m_bDirectory)
               {

                  if (m_bRecursive)
                  {

                     _register_vnode(cur.m_pathFull, strRel, true, st);
                     _scan_directory(cur.m_pathFull, strRel, bEmitEvents, actiona);

                  }
                  else
                  {

                     m_mapPathToEntry[strRel] = cur;

                  }

               }
               else if (S_ISREG(st.st_mode))
               {

                  int iFd = _register_vnode(cur.m_pathFull, strRel, false, st);
                  if (iFd < 0)
                  {

                     m_mapPathToEntry[strRel] = cur;

                  }

               }
               else
               {

                  m_mapPathToEntry[strRel] = cur;

               }

            }

            if (bEmitEvents)
            {

               ::file::action a;
               a.m_pfilewatch = this;
               a.m_pathFolder = m_pathFolder;
               a.m_pathFile = strRel;
               a.m_eaction = ::file::e_action_add;
               actiona.add(a);

            }

         }
         else
         {

            auto & prev = m_mapPathToEntry[strRel];

            if (prev.m_inode != cur.m_inode)
            {

               // Replaced via atomic rename (new inode at same path): re-register fd
               if (prev.m_iFd >= 0)
               {

                  _unregister_fd(prev.m_iFd);

               }

               struct stat st;
               if (::lstat(cur.m_pathFull.c_str(), &st) == 0 && (S_ISREG(st.st_mode) || (cur.m_bDirectory && m_bRecursive)))
               {

                  int iFd = _register_vnode(cur.m_pathFull, strRel, cur.m_bDirectory, st);
                  if (iFd < 0)
                  {

                     m_mapPathToEntry[strRel] = cur;

                  }

               }
               else
               {

                  m_mapPathToEntry[strRel] = cur;

               }

               if (bEmitEvents)
               {

                  ::file::action a;
                  a.m_pfilewatch = this;
                  a.m_pathFolder = m_pathFolder;
                  a.m_pathFile = strRel;
                  a.m_eaction = ::file::e_action_modify;
                  actiona.add(a);

               }

            }
            else if (!cur.m_bDirectory &&
                     (prev.m_mtimeSec != cur.m_mtimeSec ||
                      prev.m_mtimeNsec != cur.m_mtimeNsec ||
                      prev.m_size != cur.m_size))
            {

               prev.m_mtimeSec = cur.m_mtimeSec;
               prev.m_mtimeNsec = cur.m_mtimeNsec;
               prev.m_size = cur.m_size;

               if (prev.m_iFd >= 0 && m_mapFdToEntry.contains(prev.m_iFd))
               {

                  m_mapFdToEntry[prev.m_iFd] = prev;

               }

               if (bEmitEvents)
               {

                  ::file::action a;
                  a.m_pfilewatch = this;
                  a.m_pathFolder = m_pathFolder;
                  a.m_pathFile = strRel;
                  a.m_eaction = ::file::e_action_modify;
                  actiona.add(a);

               }

            }

         }

      }

   }


   bool watch::open(const ::file::path & pathFolder, bool bRecursive)
   {

      if (pathFolder.is_empty())
      {

         return false;

      }

      if (m_iKqueueFd < 0)
      {

         return false;

      }

      synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

      _close_all();

      struct stat st;
      if (::stat(pathFolder.c_str(), &st) != 0)
      {

         auto cerrno = c_errno();

         informationf("Error: kqueue::watch::open stat failed at directory %s : (%s)",
                      pathFolder.c_str(), cerrno.get_error_description().c_str());

         return false;

      }

      bool bIsDir = S_ISDIR(st.st_mode);

      int iFd = _register_vnode(pathFolder, "", bIsDir, st);

      if (iFd < 0)
      {

         auto cerrno = c_errno();

         informationf("Error: kqueue::watch::open failed at directory %s : (%s)",
                      pathFolder.c_str(), cerrno.get_error_description().c_str());

         return false;

      }

      m_iRootFd = iFd;
      id() = iFd;
      m_pathFolder = pathFolder;
      m_bRecursive = bRecursive;

      if (bIsDir)
      {

         ::array < ::file::action > actionaUnused;
         _scan_directory(pathFolder, "", false, actionaUnused);

      }

      return true;

   }


   bool watch::file_watch_step()
   {

      if (m_iKqueueFd < 0)
      {

         return false;

      }

      struct kevent events[64];
      struct timespec ts = m_timespecTimeOut;

      int iCount = ::kevent(m_iKqueueFd, nullptr, 0, events, 64, &ts);

      if (iCount < 0)
      {

         auto cerrno = c_errno();

         if (cerrno == EINTR)
         {

            sleep(200_ms);

         }
         else
         {

            fprintf(stderr, "kqueue::watch::file_watch_step kevent error: %d\n", cerrno.m_iErrNo);

         }

         return true;

      }

      if (iCount == 0)
      {

         return true;

      }

      ::array < ::file::action > actiona;

      {

         synchronous_lock synchronouslock(this->synchronization(), DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

         for (int i = 0; i < iCount; i++)
         {

            int iFd = static_cast < int >(events[i].ident);
            unsigned int uFflags = events[i].fflags;

            if (!m_mapFdToEntry.contains(iFd))
            {

               continue;

            }

            vnode_entry entry = m_mapFdToEntry[iFd];

            if (entry.m_bDirectory)
            {

               if (uFflags & (NOTE_DELETE | NOTE_REVOKE))
               {

                  _unregister_fd(iFd);
                  if (!entry.m_strRelative.is_empty())
                  {

                     m_mapPathToEntry.erase(entry.m_strRelative);

                     ::file::action a;
                     a.m_pfilewatch = this;
                     a.m_pathFolder = m_pathFolder;
                     a.m_pathFile = entry.m_strRelative;
                     a.m_eaction = ::file::e_action_delete;
                     actiona.add(a);

                  }

               }
               else if (uFflags & (NOTE_WRITE | NOTE_EXTEND | NOTE_LINK | NOTE_RENAME | NOTE_ATTRIB))
               {

                  _scan_directory(entry.m_pathFull, entry.m_strRelative, true, actiona);

               }

            }
            else
            {

               ::file::action a;
               a.m_pfilewatch = this;
               a.m_pathFolder = m_pathFolder;
               a.m_pathFile = entry.m_strRelative;
               a.m_eaction = ::file::e_action_none;

               if (uFflags & (NOTE_WRITE | NOTE_EXTEND | NOTE_ATTRIB))
               {

                  a.m_eaction |= ::file::e_action_modify;

                  struct stat st;
                  if (::lstat(entry.m_pathFull.c_str(), &st) == 0)
                  {

                     entry.m_mtimeSec = stat_mtime_sec(st);
                     entry.m_mtimeNsec = stat_mtime_nsec(st);
                     entry.m_size = st.st_size;
                     m_mapFdToEntry[iFd] = entry;
                     m_mapPathToEntry[entry.m_strRelative] = entry;

                  }

               }

               if (uFflags & (NOTE_DELETE | NOTE_RENAME | NOTE_REVOKE))
               {

                  a.m_eaction |= ::file::e_action_delete;
                  _unregister_fd(iFd);
                  m_mapPathToEntry.erase(entry.m_strRelative);

               }

               if (a.m_eaction != ::file::e_action_none)
               {

                  actiona.add(a);

               }

            }

         }

      }

      for (auto & a : actiona)
      {

         handle_action(&a);

      }

      return true;

   }


} // namespace kqueue_watcher
