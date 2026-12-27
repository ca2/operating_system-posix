#pragma once


#include "acme/filesystem/watcher/watcher.h"


namespace kqueue_watcher
{


   class watch;


   class watcher :
      virtual public ::file::watcher
   {
   public:


      watcher();
      ~watcher() override;


      bool file_watcher_step() override;


   };


} // namespace kqueue_watcher
