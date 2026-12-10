//
// Created by camilo on 26/04/2021. 00:02 BRT <3TBS_!!
//
#pragma once


#include "acme/filesystem/filesystem/file_context.h"


namespace acme_posix
{


   class CLASS_DECL_ACME_POSIX file_context :
      virtual public ::file_context
   {
   public:


      ::payload length(const ::file::path & path, ::payload * pvarQuery) override;
      
      bool is_read_only(const ::file::path &psz) override;

      void transfer(const ::file::path & pathNew, const ::file::path & path) override;

      void erase(const ::file::path & path) override;

      using ::file_context::move_to_trash;
      void move_to_trash(const ::file::path & path) override;

      //::file::path dropbox_client() override;


   };


} // namespace acme_posix



