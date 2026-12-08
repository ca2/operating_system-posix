//
// Created by camilo on 26/04/2021. 00:02 BRT <3TBS_!!
//
#include "platform.h"
#include "file_context.h"
#include "acme/filesystem/filesystem/directory_context.h"
#include "acme/operating_system/shared_posix/c_errno.h"
<<<<<<< HEAD
#include <stdio.h>
=======
#include "acme/platform/system.h"
#include "acme/windowing/windowing.h"
>>>>>>> refs/remotes/origin/main
#include <sys/stat.h>

#if defined(__APPLE__) || defined(LINUX) || defined(__BSD__) || defined(__SUNOS__) || defined(__HAIKU__)
#include <unistd.h>
#include <errno.h>
#endif


namespace acme_posix
{


   ::payload file_context::length(const ::file::path &path, ::payload *pvarQuery)
   {

      if (path.m_iSize != -1)
      {

         return maximum(0, path.m_iSize);

      }

      ::payload payloadLength;

   //#ifdef WINDOWS
   //
   //   WIN32_FILE_ATTRIBUTE_DATA data;
   //
   //   if (!GetFileAttributesExW(utf8_to_unicode(path), GetFileExInfoStandard, &data))
   //   {
   //
   //      varRet.set_type(::e_type_null);
   //
   //      ((::file::path &) path).m_iSize = -2;
   //
   //   }
   //   else
   //   {
   //
   //      varRet = (((::u64) data.nFileSizeHigh) << 32) | (::u64) data.nFileSizeLow;
   //
   //      ((::file::path &) path).m_iSize = varRet.m_hi;
   //
   //   }
   //
   //#else
   //
      struct stat stat;

      if (::stat(path, &stat) == -1)
      {

         payloadLength.set_type(::e_type_null);

         ((::file::path &) path).m_iSize = -2;

      }
      else
      {

         payloadLength = (iptr)stat.st_size;

         ((::file::path &)path).m_iSize = payloadLength.m_i64;

      }

   //#endif

      return payloadLength;

   }


   bool file_context::is_read_only(const ::file::path &path)
   {

      struct stat st;

      if (stat(path, &st) != 0)
         return true;

      return !(st.st_mode & S_IWUSR);

   }


   void file_context::transfer(const ::file::path & pathNew, const ::file::path & path)
   {

      ::string strOld(path);

      ::string strNew(pathNew);

      if (::rename(strOld.c_str(), strNew.c_str()) == 0)
      {

         return;

      }

      auto cerrno = c_errno();

      if (cerrno == EXDEV)
      {

         bool bIsDir = directory()->is(path);

         if (bIsDir)
         {

            directory()->create(pathNew);

         }

         copy(pathNew, path, false, e_extract_none);

         if (bIsDir)
         {

            directory()->erase(path, true);

         }
         else
         {

            erase(path);

         }

         return;

      }

      ::string strError;

      strError.formatf("Failed to move \"%s\" to \"%s\" (errno=%d)", strOld.c_str(), strNew.c_str(), cerrno.m_iErrNo);

      throw ::exception(error_io, strError);

   }


   void file_context::erase(const ::file::path &path)
   {

      if (unlink(path) != 0)
      {
      
         auto cerrno = c_errno();
      
         if (cerrno != ENOENT) // already does not exist - consider removal successful - does not issue an exception
         {
         
            string strError;
         
            strError.formatf("Failed to delete file error=%d", cerrno.m_iErrNo);
         
            throw ::exception(error_failed, strError);
      
         }
         
      }

      //return ::success;

   }


   void file_context::move_to_trash(const ::file::path & path)
   {

      system()->acme_windowing()->move_to_trash(path);

   }


   // file::path file_context::dropbox_client()
   // {
   //
   //    return directory()->dropbox_client()/ "dropbox";
   //
   // }


} // namespace acme_posix



