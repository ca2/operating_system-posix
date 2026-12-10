// Created by camilo on 2023-01-19 23:36 <3ThomasBorregaardSorensen!!
#include "platform.h"
#include "directory_context.h"
#include "file_system.h"
#include "directory_system.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "acme/platform/system.h"
#include "acme/prototype/datetime/datetime.h"


::file::path xdg_get_dir(::matter * pmatter, const ::scoped_string & scopedstr)
{

   ::file::path pathHome;

   pathHome = getenv("HOME");

   ::file::path path;

   path = pathHome / ".config/user-dirs.dirs";

   auto straLines = pmatter->file_system()->lines(path);

   string strPrefix = scopedstr + "=";

   straLines.case_insensitive_filter_begins(strPrefix);

   if(straLines.get_size() != 1)
   {

      return "";

   }

   path = straLines[0];

   path.case_insensitive_begins_eat(strPrefix);

   path.find_replace("$HOME", pathHome);

   path.trim("\"");

   return path;

}


namespace acme_posix
{


   directory_context::directory_context()
   {


   }


   directory_context::~directory_context()
   {


   }


   void directory_context::initialize(::particle * pparticle)
   {

      //auto estatus =

         ::object::initialize(pparticle);

//      if (!estatus)
//      {
//
//         return estatus;
//
//      }

      auto psystem = system();

      m_pfilesystem = psystem->m_pfilesystem.get();

      m_pdirectorysystem = psystem->m_pdirectorysystem.get();

      //return ::success;

   }


   void directory_context::init_system()
   {

      ::directory_context::init_system();

   }


   void directory_context::init_context()
   {

         ::directory_context::init_context();

   }


   ::file::path directory_context::music()
   {

      if(m_pathMusic.has_character())
      {

         return m_pathMusic;

      }

      ::file::path path = xdg_get_dir(this, "XDG_MUSIC_DIR");

      if(path.has_character())
      {

         m_pathMusic = path;

         return path;

      }

      path = getenv("HOME");

      path /= "Music";

      m_pathMusic = path;

      return path;

   }


   ::file::path directory_context::video()
   {

      if(m_pathVideo.has_character())
      {

         return m_pathVideo;

      }

      ::file::path path = xdg_get_dir(this, "XDG_VIDEOS_DIR");

      if(path.has_character())
      {

         m_pathVideo = path;

         return path;

      }

      path = getenv("HOME");

      path /= "Videos";

      m_pathVideo = path;

      return path;

   }


   ::file::path directory_context::image()
   {

      if(m_pathImage.has_character())
      {

         return m_pathImage;

      }

      ::file::path path = xdg_get_dir(this, "XDG_PICTURES_DIR");

      if(path.has_character())
      {

         m_pathImage = path;

         return path;

      }

      path = getenv("HOME");

      path /= "Pictures";

      m_pathImage = path;

      return path;

   }


   ::file::path directory_context::document()
   {

      if(m_pathDocument.has_character())
      {

         return m_pathDocument;

      }

      ::file::path path = xdg_get_dir(this, "XDG_DOCUMENTS_DIR");

      if(path.has_character())
      {

         m_pathDocument = path;

         return path;

      }

      path = getenv("HOME");

      path /= "Documents";

      m_pathDocument = path;

      return path;

   }


   ::file::path directory_context::download()
   {

      if(m_pathDownload.has_character())
      {

         return m_pathDownload;

      }

      ::file::path path = xdg_get_dir(this, "XDG_DOWNLOAD_DIR");

      if(path.has_character())
      {

         m_pathDownload = path;

         return path;

      }

      path = getenv("HOME");

      path /= "Downloads";

      m_pathDownload = path;

      return path;

   }


   ::file::path directory_context::trash_that_is_not_trash(const ::file::path & path)
   {

      if (path.is_empty())
      {

         return "";

      }

      if (path.contains("://"))
      {

         throw ::exception(error_not_supported, "Trash is only supported for local filesystem paths.");

      }

      ::file::path pathHome = directory_system()->home();

      if (pathHome.is_empty())
      {

         throw ::exception(error_failed, "Home directory is not available.");

      }

      ::file::path pathTrashRoot = pathHome / "trash_that_is_not_trash";

      if (path == pathTrashRoot || ::string(pathTrashRoot).begins(::string(path) + "/"))
      {

         throw ::exception(error_invalid_usage, "Cannot move the trash directory into itself.");

      }

      ::string strTimestamp = datetime()->date_time_text_for_file();

      ::string strRelative(path.folder());

      if (strRelative == ::string(pathHome))
      {

         strRelative.empty();

      }
      else if (!strRelative.begins_eat(::string(pathHome) + "/"))
      {

         strRelative.trim_left("/");

      }

      if (strRelative.has_character())
      {

         return pathTrashRoot / strTimestamp / strRelative;

      }

      return pathTrashRoot / strTimestamp;

   }
   //
   //
   // ::file::path directory_context::dropbox_client()
   // {
   //
   //    return directory_system()->home() / "bin";
   //
   // }


} // namespace acme_posix



