//
// Created by camilo on 19/01/2021. --<33ThomasBS!!
//
#include "platform.h"
#include "node.h"
#include "file_system.h"
#include "directory_system.h"
#include "acme/parallelization/mutex.h"
#include "exclusive.h"
#include "acme/exception/interface_only.h"
#include "acme/filesystem/file/exception.h"
#include "acme/filesystem/filesystem/directory_context.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "acme/filesystem/filesystem/listing.h"
#include "acme/filesystem/filesystem/path_system.h"
#include "acme/operating_system/posix/_.h"
#include "acme/parallelization/single_lock.h"
#include "acme/platform/application.h"
#include "acme/platform/system.h"
#include "acme/prototype/datetime/datetime.h"
#include "acme/prototype/string/command_line.h"
#include "acme/prototype/string/str.h"
#include "acme/prototype/prototype/memory.h"
#include "acme/windowing/windowing.h"
#include "acme/constant/windowing2.h"

#include "acme/_operating_system.h"
#include "acme/operating_system/ansi/_pthread.h"
#include <poll.h>
#include <errno.h>
#ifdef __HAIKU__
#include <OS.h>
#endif
#ifdef __SUNOS__
#include <sys/resource.h>
#endif
#include "pty_process.h"
#define DEEP_LOG_HERE 0

template < typename POINTER_TYPE >
class array_of_malloced_pointer_base :
virtual public ::numeric_array_base < POINTER_TYPE >
	{
	public:
	
	array_of_malloced_pointer_base()
	{
	}
	~array_of_malloced_pointer_base()
	{
	deallocate();
	}
	
	void	deallocate()
	{
		for(auto & p : *this)
		{
			if(::is_set(p)) 
			{
				::free(p);
				p=nullptr;
			}
		}
	}
	
	
	};


template < typename POINTER_TYPE >
using array_of_malloced_pointer = ::array_particle < array_of_malloced_pointer_base< POINTER_TYPE > >;


::string __expand_environment_variables(const ::scoped_string & scopedstr);
	
::pointer < ::array_of_malloced_pointer < char * > > strdupa_from_command_arguments(const ::string_array_base & stra)
{

	::pointer < ::array_of_malloced_pointer < char * > > p;
	
	p = allocateø ::array_of_malloced_pointer < char * > ();
	
	for(auto & str:stra)
	{
	
		p->add_item(::c::strdup(str));
		
	}
	
	return p;
	
}

#include <signal.h>

#if defined(__BSD__)


#include <sys/types.h>
#include <sys/sysctl.h>
#include <errno.h>

#endif


#if defined(__APPLE__) || defined(NETBSD) || defined(FREEBSD) || defined(__SUNOS__)

#define HOST_NAME_MAX _POSIX_HOST_NAME_MAX

#endif


#include <sys/wait.h>
#include <unistd.h>
//#if !defined(__ANDROID__)
//#if defined(OPENBSD)
//#include <glob.h>
//#else
//#include <wordexp.h>
//#endif
//#endif
#include <fcntl.h>


//
//struct sigaction g_sigactionFpe;
//
//struct sigaction g_sigactionFpeOld;



#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/select.h>
//#include <sched.h>

#if defined(__clang__) && !defined(__ANDROID__)
::string clang_backtrace();
#endif


//void sigfpe_sigaction(int signum, siginfo_t * psiginfo, void * p)
//{
//
//   throw standard_sigfpe(signum, psiginfo, p);
//
//}
//
//
//
//void install_sigfpe_handler()
//{
//
//   zero(g_sigactionFpe);
//
//   zero(g_sigactionFpeOld);
//
//   g_sigactionFpe.sa_sigaction = &sigfpe_sigaction;
//
//   sigemptyset(&g_sigactionFpe.sa_mask);
//
//   g_sigactionFpe.sa_flags = SA_SIGINFO | SA_NODEFER;
//
//   sigaction(SIGFPE, &g_sigactionFpe, &g_sigactionFpeOld);
//
//}
//
//
//void uninstall_sigfpe_handler()
//{
//
//   sigaction(SIGFPE, &g_sigactionFpeOld, nullptr);
//
//}



void init_chldstatus_cs();


void term_chldstatus_cs();


void os_post_quit();


void ansios_sigchld_handler(int sig);


void apex_application_run(const_char_pointer pszAppName, const_char_pointer pszProgName);


//#include "_linux.h"
//#include "acme/platform/app_core.h"
#include <sys/types.h>
#include <unistd.h>
#include <signal.h>
#undef USE_MISC

#include <sys/wait.h>
#include <spawn.h>
#include <sys/stat.h>
#include <unistd.h>
#include "node.h"


// int create_process6(const ::string & _cmd_line, int * pprocessId);

CLASS_DECL_ACME void dll_processes(u32_array & dwa, string_array_base & straProcesses, const ::scoped_string & scopedstrDll)
{

   __UNREFERENCED_PARAMETER(dwa);
   __UNREFERENCED_PARAMETER(straProcesses);
   __UNREFERENCED_PARAMETER(scopedstrDll);

}




#include <sys/types.h>
#include <sys/utsname.h>
#include <unistd.h>

#include <cstdio>

#if defined(FREEBSD) || defined(__FreeBSD__)

#include <sys/sysctl.h>
#define file sysuser_file
#define user sysuser_user
#include <sys/user.h>
#undef file
#undef user

#endif

namespace acme_posix
{

   bool get_uname_information(
      struct utsname & information)
   {

      zero(information);

      return uname(&information) == 0;

   }


   ::string normalized_uname_version(
      const_char_pointer pszVersion)
   {

      if (::is_null(pszVersion))
      {

         return {};

      }

      ::string strVersion = pszVersion;

      strVersion.trim();

      // uname's version field sometimes contains tabs/newlines.
      strVersion.find_replace("\r", " ");
      strVersion.find_replace("\n", " ");
      strVersion.find_replace("\t", " ");

      while (strVersion.contains("  "))
      {

         strVersion.find_replace("  ", " ");

      }

      return strVersion;

   }

   node::node()
   {

      //m_pAcmePosix = this;

      init_chldstatus_cs();

      //install_sigfpe_handler();

   }


   node::~node()
   {

      //      if(m_pGtkSettingsDefault)
      //      {
      //
      //         g_object_unref(m_pGtkSettingsDefault);
      //
      //      }

      //uninstall_sigfpe_handler();

      term_chldstatus_cs();

   }


//      ::e_status node::call_async(const_char_pointer pszPath, const_char_pointer pszParam, const_char_pointer pszDir, ::e_display edisplay, bool bPrivileged, ::u32 * puiPid)
//      {
//
//         throw ::interface_only();
//
//         throw ::interface_only();
//
//      }


//      ::e_status node::call_sync(const_char_pointer pszPath, const_char_pointer pszParam, const_char_pointer pszDir, ::e_display edisplay, const class time & timeTimeout, ::property_set & set)
//      {
//
//         throw ::interface_only();
//
//         throw ::interface_only();
//
//      }


   void node::dbus_init()
   {



   }

   void node::initialize(::particle * pparticle)
   {

      //auto estatus =
      //
      //
      ::platform::node::initialize(pparticle);

//         if(!estatus)
//         {
//
//            return estatus;
//
//         }
//
//         return estatus;

   }


   void node::install_sigchld_handler()
   {

//
//
//         struct sigaction sa;
//
//         zero(sa);
//
//         sa.sa_handler = &ansios_sigchld_handler;
//
//         sigemptyset(&sa.sa_mask);
//
//         sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;
//
//         sigaction(SIGCHLD, &sa, nullptr);

      //return ::success;

   }

   // void node::call_async see process_process.cpp
   // void node::call_sync see process_process.cpp
   // void node::create_process see process_process.cpp
   // void node::_create_process3 see process_process.cpp
   // void node::run_silent see process_process.cpp

   // void node::module_path_from_pid see process_process.cpp
   // void node::module_path_get_pid see process_process.cpp
   // void node::command_line_from_pid see process_process.cpp
   // void node::is_shared_library_busy see process_process.cpp
   // void node::is_shared_library_busy see process_process.cpp

   bool node::is_process_running(::process_identifier pid)
   {

      return ::platform::node::is_process_running(pid);

   }


   ::file::path_array_base node::process_identifier_modules_paths(::process_identifier processidentifier)
   {

      printf_line("node::process_identifier_modules_paths THROW INTERFACE ONLY");

      throw ::interface_only();

      return {};

   }


   bool node::load_modules_diff(string_array_base& straOld, string_array_base& straNew, const ::scoped_string & scopedstrExceptDir)
   {

      throw ::interface_only();

      return false;

   }


   ::process_identifier_array node::processes_identifiers()
   {
      
      information() << "acme_posix::node::processes_identifiers THROW INTERFACE ONLY";

      throw ::interface_only();

      return {};

   }

   /// by camilo on 2023-11-01 06:17 <3ThomasBorregaardSorensen!!
   ::process_identifier node::current_process_identifier()
   {

      return ::getpid();

   }


   ::pointer < ::parallelization::mutex > node::create_local_named_mutex(::particle * pparticleContext, bool bInitialOwner, const ::scoped_string & scopedstrName, security_attributes * psecurityattributes)
   {

      return allocateø ::parallelization::mutex(pparticleContext, bInitialOwner, "Local/" + scopedstrName, psecurityattributes);

   }


   ::pointer < ::parallelization::mutex > node::create_global_named_mutex(::particle * pparticleContext, bool bInitialOwner, const ::scoped_string & scopedstrName, security_attributes * psecurityattributes)
   {

      return allocateø ::parallelization::mutex(pparticleContext, bInitialOwner, "Global/" + scopedstrName, psecurityattributes);

   }



   ::pointer<::parallelization::mutex>node::open_named_mutex(::particle * pparticle, const_char_pointer lpszName)
{

#ifdef WINDOWS

   HANDLE h = ::OpenMutexW(SYNCHRONIZE, false, utf8_to_unicode(lpszName));

   if (h == nullptr || h == INVALID_HANDLE_VALUE)
   {

      return nullptr;

   }

   auto pmutex = allocateø mutex(e_create_new, lpszName, h);

   return pmutex;

#elif defined(MUTEX_NAMED_POSIX)

   string strName = pstrName;

   sem_t * psem;

   int isCreator = 0;

   if ((psem = sem_open(strName, O_CREAT | O_EXCL, 0666, 1)) != SEM_FAILED)
   {

      isCreator = 1;

   }
   else
   {

      psem = sem_open(strName, 0);

      if (psem == SEM_FAILED)
      {

         //throw ::exception(resource_exception(papp,"failed to create named mutex"));
         throw ::exception(error_resource);

      }

   }

   auto pmutex = allocateø mutex(strName, psem, isCreator);

   return pmutex;

#elif defined(MUTEX_NAMED_FD)

   if (lpszName == nullptr || *lpszName == '\0')
   {

      return nullptr;

   }

   set_last_status(::success);

   ::file::path path;

   string strName(lpszName);

   strName.find_replace(":", "_");

   if (strName.case_insensitive_begins("Global"))
   {

      path = "/var/tmp/ca2/lock/mutex/named";

   }
   else
   {

#ifdef __APPLE__

      path = getenv("HOME");

      path /= "Library/ca2/lock/mutex/named";

#else

      path = getenv("HOME");

      path /= ".config/ca2/lock/mutex/named";

#endif

   }

   path /= strName;

//   auto pdirectorysystem = pparticle->directory_system();
//
//   auto pathFolder = path.folder();
//
//   pdirectorysystem->create(pathFolder);
//
//   if(!pdirectorysystem->is(pathFolder))
//   {
//
//      throw ::exception(error_failed, "Could not create folder for the named mutex: " + path.folder());
//
//   }

   int iFd = open(path, O_RDWR | O_CLOEXEC);

   if (iFd < 0)
   {

      throw_file_errno_exception(path, ::file::e_open_none, "open, O_RDWR, S_IRWXU");

   }

   //m_pszName = strdup(path);

   //pthread_mutexattr_t attr;

   //pthread_mutexattr_init(&attr);

   //pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);

   //pthread_mutex_init(m_pmutex, &attr);

   auto pmutex = allocateø ::parallelization::mutex(e_create_new, lpszName, iFd, false);

   return pmutex;

#elif defined(POSIX_NAMED_VSEM)

   if(pstrName == nullptr || *pstrName == '\0')
      return nullptr;

   string strName = pstrName;

   key_t key = ftok(strName, 0); //Generate a unique key or supply a value

   int semid = semget(
               key, // a unique identifier to identify semaphore set
               1,  // number of semaphore in the semaphore set
               0666 // permissions (rwxrwxrwx) on the ___new
               //semaphore set and creation flag
               );
   if(semid < 0)
   {

      return nullptr;

   }

   auto pmutex = allocateø mutex(strName, key, semid);

   return pmutex;

#endif

}


   ::pointer < ::parallelization::mutex > node::open_local_named_mutex(::particle * pparticleContext, const ::scoped_string & scopedstrName)
   {

      return open_named_mutex(pparticleContext, "Local/" + scopedstrName);

   }


   ::pointer < ::parallelization::mutex > node::open_global_named_mutex(::particle * pparticleContext, const ::scoped_string & scopedstrName)
   {

      return open_named_mutex(pparticleContext, "Global/" + scopedstrName);

   }


   ::pointer < ::acme::exclusive > node::get_exclusive(::particle * pparticleContext, const ::scoped_string & scopedstrName, security_attributes * psecurityattributes)
   {

      return allocateø exclusive(pparticleContext, scopedstrName);

   }

//      atom_array node::module_path_get_pid(const_char_pointer pszModulePath, bool bModuleNameIsPropertyFormatted)
//      {
//
//         return ::platform::node::module_path_get_pid(scopedstrModulePath, bModuleNameIsPropertyFormatted);
//
//
//      }




   

   bool node::process_contains_module(string& strImage, ::process_identifier processID, const ::scoped_string & scopedstrLibrary)
   {

      return ::platform::node::process_contains_module(strImage, processID, scopedstrLibrary);

   }


::process_identifier_array node::shared_library_process(string_array_base& straProcesses, const ::scoped_string & scopedstrLibrary)
   {

      throw ::interface_only();

   }


   string node::get_environment_variable(const ::scoped_string & scopedstrEnvironmentVariable)
   {

      return ::getenv(scopedstrEnvironmentVariable);

   }


   void node::set_environment_variable(const ::scoped_string & scopedstrEnvironmentVariable, const ::scoped_string & scopedstrPayload)
   {
      
      ::string strKey(scopedstrEnvironmentVariable);
      
      ::string strPayload(scopedstrPayload);

      ::setenv(strKey, strPayload, 1);

   }

   void node::unset_environment_variable(const ::scoped_string & scopedstrEnvironmentVariable)
   {
   
      ::unsetenv(scopedstrEnvironmentVariable);
      
   }


   string node::expand_environment_variables(const ::scoped_string & scopedstr)
   {

      return ::__expand_environment_variables(scopedstr);

   }

   
//   
//
//      array <::serial::port_info> node::list_serial_ports()
//      {
//
//         throw ::interface_only();
//
//         return ::array <::serial::port_info>();
//
//      }


   void node::reboot()
   {
#if defined(LINUX)
      // One request through the desktop's polkit agent. systemctl can fall back
      // to a second, different authorization request after reboot is denied.
      ::string error;
      ::i32 exitCode = -1;
      get_posix_shell_command_output(
         "gdbus call --system --interactive --timeout 300 "
         "--dest org.freedesktop.login1 --object-path /org/freedesktop/login1 "
         "--method org.freedesktop.login1.Manager.Reboot true",
         e_posix_shell_system_default, &error, &exitCode, 5_min);
      if (exitCode != 0)
      {
         throw ::exception(error_failed, "The system did not authorize the restart.", error);
      }
#elif !defined(APPLE_IOS)
      if (::system("systemctl reboot") != 0) throw ::exception(error_failed);
#endif

      //return success;

   }


   // http://stackoverflow.com/questions/150355/programmatically-find-the-number-of-cores-on-a-machine
   // http://stackoverflow.com/users/1275169/l3x
   int node::_get_proc_stat_core_count()
   {

#if defined(FREEBSD) || defined(OPENBSD)

      int mib[4];
      int numCPU;
      std::size_t len = sizeof(numCPU);

/* set the mib for hw.ncpu */
      mib[0] = CTL_HW;
#if defined(FREEBSD)  || defined(OPENBSD)
      mib[1] = HW_NCPU;  // alternatively, try HW_NCPU;
#else
      mib[1] = HW_AVAILCPU;  // alternatively, try HW_NCPU;

#endif

/* get the number of CPUs from the system */
      sysctl(mib, 2, &numCPU, &len, NULL, 0);

      if (numCPU < 1)
      {
         mib[1] = HW_NCPU;
         sysctl(mib, 2, &numCPU, &len, NULL, 0);
         if (numCPU < 1)
            numCPU = 1;
      }

      return numCPU;

#else

      string str = file_system()->as_string("/proc/stat");

      string_array_base stra;

      stra.add_lines(str);

      return (int) stra.predicate_get_count([](auto str) { return str.begins("cpu"); });

#endif

   }


//   void node::aaa_user_post(const ::procedure & procedure)
//   {
//
//      ::platform::node::aaa_node_post(procedure);
//
//   }



   void node::call_async(const ::scoped_string & scopedstrPath, const ::scoped_string & scopedstrParam, const ::scoped_string & scopedstrDir, ::e_display edisplay,
      bool bPrivileged, ::u32 * puiPid)
   {

      string strCmdLine;

      strCmdLine = scopedstrParam;

      if (ansi_length(scopedstrParam) > 0)
      {

         strCmdLine += " ";

         strCmdLine += scopedstrParam;

      }

      auto processId = create_process(strCmdLine);

      if (puiPid != nullptr)
      {

         *puiPid = (::u32) processId;

      }

   }


   void node::call_sync(const ::scoped_string & scopedstrPath, const ::scoped_string & scopedstrParam, const ::scoped_string & scopedstrDir, ::e_display edisplay,
      const class time & timeTimeout, ::property_set & set, int * piExitCode)
   {

      string strCmdLine;

      strCmdLine = scopedstrPath;

      if (ansi_length(scopedstrParam) > 0)
      {

         strCmdLine += " ";

         strCmdLine += scopedstrParam;

      }

      auto processId = create_process(strCmdLine);
      
      pid_t pid = (pid_t) processId;

      while (true)
      {

         if (kill(pid, 0) == -1)
         {

            auto cerrno = c_errno();

            if (cerrno == ESRCH) // No process can be found corresponding to processId
            {

               break;

            }

         }

         sleep(1_ms);

      }

      set["pid"] = processId;

   }


::process_identifier node::create_process(const ::scoped_string & scopedstrCommandLine)
   {

      string_array_base stra;

      stra = get_c_args_for_c(scopedstrCommandLine);

      address_array_base < char * > argv;

      for (auto & str : stra)
      {

         argv.add((char *)str.c_str());

      }

      argv.add(nullptr);

      auto envp = ::system()->m_envp;

      pid_t pid = 0;

      string strExe = argv[0];

#ifdef __ANDROID__

      int status = -1;

      throw ::exception(todo);

#else

      int status = posix_spawn(&pid, argv[0], nullptr, nullptr, argv.data(), envp);

#endif

      if (status == 0)
      {

         if (strExe.case_insensitive_ends("_app_core_clockverse"))
         {

            informationf("app-core/clockverse");

         }

//         if (pprocessId != nullptr)
//         {
//
//            *pprocessId = pid;
//
//         }

         return pid;

      }
      else
      {

         if (strExe.case_insensitive_ends("_app_core_clockverse"))
         {

            informationf("app-core/clockverse");

         }

         throw ::exception(error_failed, "posix::acme_posix::create_process");

      }

   }


   int node::_create_process3(const ::string & _cmd_line, int * pprocessId)
   {

      //char *   exec_path_name;

      char * cmd_line;

      //char *   cmd_line2;

      cmd_line = ansi_dup(_cmd_line);

      if (cmd_line == nullptr)
      {

         return 0;

      }

      char * argv[1024 + 1];

      int      argc = 0;

      prepare_argc_argv(argc, argv, cmd_line);

      pid_t pid;

      int status;

      auto envp = ::system()->m_envp;

#ifdef __ANDROID__

      status = -1;

      throw ::exception(todo);

#else

      status = posix_spawn(&pid, argv[0], nullptr, nullptr, argv, envp);

#endif

      free(cmd_line);

      if (status == 0)
      {

         return 1;

      }
      else
      {

         return 0;

      }

   }


   void node::run_silent(const ::scoped_string & scopedstrFunct, const ::scoped_string & scopedstrstrParams)
   {

#if defined(UNIVERSAL_WINDOWS)

      throw ::interface_only();

#elif defined(WINDOWS_DESKTOP)

      STARTUPINFO StartupInfo;

      PROCESS_INFORMATION ProcessInfo;

      char Args[4096];

      char * pEnvCMD = nullptr;

      const ::scoped_string & scopedstrDefaultCMD = "CMD.EXE";

      ULONG rc;

      memory_set(&StartupInfo, 0, sizeof(StartupInfo));

      StartupInfo.cb = sizeof(STARTUPINFO);

      StartupInfo.dwFlags = STARTF_USESHOWWINDOW;

      StartupInfo.wShowWindow = SW_HIDE;

      Args[0] = 0;

      pEnvCMD = getenv("COMSPEC");

      if (pEnvCMD)
      {

         strcpy(Args, pEnvCMD);

      }
      else
      {

         strcpy(Args, pDefaultCMD);

      }

      // "/c" option - Do the command then terminate the command window
      ansi_concatenate(Args, " /c ");
      //the application you would like to run from the command window
      ansi_concatenate(Args, strFunct);
      ansi_concatenate(Args, " ");
      //the parameters passed to the application being run from the command window.
      ansi_concatenate(Args, strstrParams);

      if (!CreateProcessW(nullptr, wstring(Args), nullptr, nullptr, false,
         CREATE_NEW_CONSOLE,
         nullptr,
         nullptr,
         &StartupInfo,
         &ProcessInfo))
      {

         return ::GetLastError();

      }

      WaitForSingleObject(ProcessInfo.hProcess, U32_INFINITE_TIMEOUT);

      if (!GetExitCodeProcess(ProcessInfo.hProcess, &rc))
      {

         rc = 0;

      }

      CloseHandle(ProcessInfo.hThread);

      CloseHandle(ProcessInfo.hProcess);

      return rc;

#else

      string strCmdLine;

      strCmdLine = scopedstrFunct;

      if (scopedstrstrParams.has_character())
      {

         strCmdLine += " ";

         strCmdLine += scopedstrstrParams;

      }

      //::u32 processId;

      auto processId = create_process(strCmdLine);
      //         {
      //
      //            return -1;
      //
      //         }
      
      pid_t pid = (pid_t) processId;

      while (true)
      {

         if (kill(pid, 0) == -1 && errno == ESRCH) // No process can be found corresponding to processId
         {

            break;

         }

         preempt(100_ms);

      }

      //return 0;

#endif

   }


   //::e_status node::shell_execute_sync(const ::scoped_string & scopedstrFile, const ::scoped_string & scopedstrParams, ::time timeTimeout)
   //{

   //   ::property_set set;

   //   call_sync(scopedstrFile, pszParams, ::file::path(scopedstrFile).folder(), e_display_none, timeTimeout, set);

   //   return ::success;

   //}


   ::file::path node::process_identifier_module_path(::process_identifier iPid)
   {

#if (defined(FREEBSD) || defined(NETBSD)) && defined(KERN_PROC_PATHNAME)

      // FreeBSD and NetBSD expose the executable path through sysctl even
      // when procfs is not mounted.
      int mib[4] = { CTL_KERN, KERN_PROC, KERN_PROC_PATHNAME, (int) iPid };
      char szPath[4096]{};
      size_t sizePath = sizeof(szPath) - 1;

      if (::sysctl(mib, 4, szPath, &sizePath, nullptr, 0) == 0
         && sizePath > 0)
      {

         szPath[sizePath] = '\0';
         return szPath;

      }

#endif

      struct stat sb;

      int iSize;

      string str;

#if defined(FREEBSD) || defined(OPENBSD)

      str = "/proc/" + ::as_string(iPid) + "/file";

#else

      str = "/proc/" + ::as_string(iPid) + "/exe";

#endif

      memory mem;

      ssize_t s;

      bool iTry;

      if (lstat(str, &sb) == -1)
      {

      retry:

         iSize = 1024 * 4;

         iTry = 1;

         sb.st_size = iSize - 1;

      }
      else
      {

         iSize = (int)(sb.st_size + 1);

         iTry = 0;

      }
#if MEMDLEAK
      mem.m_strTag = "memory://function=module_path_from_pid";
#endif
      mem.set_size(iSize);

      s = readlink(str, (char *)mem.data(), iSize);

      if (s < 0)
      {

         return {};

      }

      if (s > sb.st_size)
      {

         if (iTry <= 0)
         {

            goto retry;

         }
         else
         {

            return "";

         }

      }

      mem.data()[s] = '\0';

      return (const_char_pointer )mem.data();

   }


   //      ::i32_array_base node::module_path_get_pid(const ::scoped_string & scopedstrPath)
   //      {
   //
   //         ::i32_array_base ia;
   //
   //         ::file::path_array_base stra;
   //
   //         ::dir::ls_dir(stra, "/proc/");
   //
   //         for(auto & strPid : stra)
   //         {
   //
   //            int iPid = atoi(strPid.title());
   //
   //            if(iPid > 0)
   //            {
   //
   //               string strPath =module_path_from_pid(iPid);
   //
   //               if(strPath	 == pszPath)
   //               {
   //
   //                  ia.add(iPid);
   //
   //               }
   //
   //            }
   //
   //         }
   //
   //         return ia;
   //
   //      }


::process_identifier_array node::module_path_processes_identifiers(const ::scoped_string & scopedstr, bool bModuleNameIsPropertyFormatted)
   {

      information("os/linux_process.cpp app_get_pid (" + string(scopedstr) + ")");

      ::process_identifier_array ia;

#if defined(FREEBSD)

      auto processidentifiera = processes_identifiers();

      for (auto iPid : processidentifiera)
      {

         if (iPid > 0)
         {

            ::file::path path = process_identifier_module_path(iPid);

            string strPath = path;

            strPath.case_insensitive_ends_eat(" (deleted)");

            if (strPath == scopedstr)
            {

               ia.add(iPid);

            }

         }

      }

      return ia;

#endif

      ::file::listing_base listing;

      listing.set_folder_listing("/proc");

      directory_system()->enumerate(listing);

      string str(scopedstr);

      str = "app=" + str;

      string strApp(scopedstr);

      strApp.find_replace("-", "_");

      strApp.find_replace("/", "_");

      string strApp2;

      strApp2 = "_" + strApp;

      for (auto & pathPid : listing)
      {

         int iPid = atoi(pathPid.title());

         if (iPid > 0)
         {

            //if(iPid == 22912)
            //{
            //informationf("22912");
            //}
            ::file::path path = process_identifier_module_path(iPid);

            if (path.has_character())
            {

               //information(path + "\n");

            }

            //string strTitle = path.title();

            string strPath = path;

            strPath.case_insensitive_ends_eat(" (deleted)");

            //if (strTitle == strApp ||
               //  strTitle == strApp2)
            if (strPath == scopedstr)
            {

               ia.add(iPid);

            }
//            else
//            {
//
//               string strCmdLine = command_line_from_pid(iPid);
//
//               auto args = get_c_args_from_string(strCmdLine);
//
//               if (args.find_first(str) > 0)
//               {
//
//                  ia.add(iPid);
//
//               }
//
//            }

         }

      }

      return ia;

   }


   string node::process_identifier_command_line(::process_identifier iPid)
   {

      string_array_base stra;

      string str;

      str = "/proc/" + ::as_string(iPid) + "/cmdline";

      memory mem = file_system()->as_memory(str);

      if(mem.is_empty())
      {

         return {};

      }

      const_ansi_range rangeArgument;

      //char ch;

      rangeArgument.m_begin = (const_char_pointer )mem.begin();

      rangeArgument.m_end = (const_char_pointer )mem.data();

      bool bHasSpace = false;

      while(true)
      {

         if (rangeArgument.m_end >= (const_char_pointer )mem.end() || *rangeArgument.m_end == '\0')
         {

            if(rangeArgument.has_character())
            {

               if (bHasSpace)
               {

                  stra.add("\"" + rangeArgument + "\"");

               }
               else
               {

                  stra.add(rangeArgument);

               }

            }

            if(rangeArgument.m_end >= (const_char_pointer )mem.end())
            {

               break;

            }

            rangeArgument.m_end++;

            rangeArgument.m_begin = rangeArgument.m_end;

            bHasSpace = false;

         }
         else if(!bHasSpace)
         {

            bHasSpace = character_isspace(*rangeArgument.m_end);

         }

         rangeArgument.m_end++;

      }

      return stra.implode(" ");

      /* the easiest case: we are in freebsd */
//    ssize_t s = readlink (str, path, iSize);

      //  if(s == -1)
      //{
      // return "";
      //}

      //path[s] = '\0';

      //return path;

   }


//   bool node::is_shared_library_busy(::process_identifier processid, const string_array_base & stra)
//   {
//
//      return false;
//
//   }
//
//
//   bool node::is_shared_library_busy(const string_array_base & stra)
//   {
//
//      return false;
//
//   }

//#if defined(__clang__) && !defined(__ANDROID__)
//   ::string node::get_callstack()
//   {
//
//      return clang_backtrace();
//
//   }
//
//#endif


   bool node::stdin_has_input_events()
   {


      // cc.byexamples.com calls this int kbhit(), to mirror the Windows console
      //  function of the same name.  Otherwise, the code is the same.
      struct timeval tv;
      fd_set fds;
      tv.tv_sec = 0;
      tv.tv_usec = 0;
      FD_ZERO(&fds);
      FD_SET(STDIN_FILENO, &fds);
      select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv);
      return (FD_ISSET(0, &fds));
   }


//   bool node::stdin_wait_char(void)
//   {
//      struct timeval tv;
//      fd_set fds;
//      tv.tv_sec = INT_MAX; // Almost infinite wait
//      tv.tv_usec = 0;
//      FD_ZERO(&fds);
//      FD_SET(STDIN_FILENO, &fds);
//      select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv);
//      return (FD_ISSET(0, &fds));
//   }


   void node::flush_stdin()
   {

      while (stdin_has_input_events())
      {

         int iGetChar = getchar();

         if(iGetChar == EOF)
         {

            break;

         }

      }

   }


   bool node::set_process_priority(::enum_priority epriority)
{
#ifdef __HAIKU__
      int32 priority;
      switch (epriority)
      {
      case e_priority_idle: priority = B_LOWEST_ACTIVE_PRIORITY; break;
      case e_priority_lowest: priority = B_LOW_PRIORITY; break;
      case e_priority_below_normal: priority = 8; break;
      case e_priority_normal: priority = B_NORMAL_PRIORITY; break;
      case e_priority_above_normal: priority = B_DISPLAY_PRIORITY; break;
      case e_priority_highest: priority = B_URGENT_DISPLAY_PRIORITY; break;
      case e_priority_time_critical: priority = B_REAL_TIME_PRIORITY; break;
      default: return false;
      }
      thread_info current;
      if (get_thread_info(find_thread(nullptr), &current) != B_OK) return false;
      int32 cookie = 0;
      thread_info info;
      bool success = true;
      while (get_next_thread_info(current.team, &cookie, &info) == B_OK)
      {
         auto status = set_thread_priority(info.thread, priority);
         if (status != B_OK && status != B_BAD_THREAD_ID)
         {
            warning() << "Could not set Haiku thread priority: thread=" << info.thread << ", status=" << status;
            success = false;
         }
      }
      return success;
#elif defined(__SUNOS__)
      int iNice;
      switch (epriority)
      {
      case e_priority_idle: iNice = 19; break;
      case e_priority_lowest: iNice = 10; break;
      case e_priority_below_normal: iNice = 5; break;
      case e_priority_normal: iNice = 0; break;
      case e_priority_above_normal: iNice = -5; break;
      case e_priority_highest: iNice = -10; break;
      case e_priority_time_critical: iNice = -20; break;
      default: return false;
      }
      // A priority request must not prevent application startup when the
      // desktop user has no permission to decrease the process nice value.
      // This changes TS priority only, not the real-time scheduling class.
      if (::setpriority(PRIO_PROCESS, 0, iNice) == 0)
         return true;
      int iError = errno;
      warning() << "Could not set process priority: nice=" << iNice
         << ", errno=" << iError;
      return false;
#else
      
//#ifdef LINUX
      
//#error "please transfer the code commented below to linux-operating_system"
//
//#else
      
      return ::platform::node::set_process_priority(epriority);
#endif
      
///#endif
      
      
   }
//   {
//
//      int iPolicy = SCHED_OTHER;
//
//      sched_param schedparam;
//
//      schedparam.sched_priority = 0;
//
//      get_os_priority(&iPolicy, &schedparam, epriority);
//
//      sched_setscheduler(0, iPolicy, &schedparam);
//
//      return true;
//
//   }


   //void node::command_system(string_array_base & straOutput, int& iExitCode, const scoped_string & scopedstr, enum_command_system ecommandsystem, const class time & timeTimeout, ::particle * pparticleSynchronization, ::file::file * pfileLog)
   int node::__command_system(const ::scoped_string & scopedstr, const ::scoped_string & scopedstrPipe, const ::trace_function & functionTrace)
   {

      ::e_status estatus = success;

      int stdout_fds[2] = {};

      int iExitCode = 0;

      int iError = pipe(stdout_fds);

      if (iError != 0)
      {

         auto cerrno = c_errno();

         estatus = cerrno.estatus();

         throw ::exception(estatus);

      }

      int stderr_fds[2] = {};

      iError = pipe(stderr_fds);

      if (iError != 0)
      {

         auto cerrno = c_errno();

         estatus = cerrno.estatus();

         throw ::exception(estatus);

      }

      int stdin_fds[2] = {};

      if(scopedstrPipe.has_character())
      {

         iError = pipe(stdin_fds);

         if (iError != 0)
         {

            auto cerrno = c_errno();

            estatus = cerrno.estatus();

            throw ::exception(estatus);

         }

      }

      string strOutput;

      string strError;

      const pid_t pid = ::fork();

      if (!pid)
      {

         while ((dup2(stdout_fds[1], STDOUT_FILENO) == -1) && (errno == EINTR))
         {}

         while ((dup2(stderr_fds[1], STDERR_FILENO) == -1) && (errno == EINTR))
         {}

         if(scopedstrPipe.has_character())
         {

            while ((dup2(stdin_fds[0], STDIN_FILENO) == -1) && (errno == EINTR))
            {}

         }

         close(stdout_fds[0]);

         close(stdout_fds[1]);

         close(stderr_fds[0]);

         close(stderr_fds[1]);

         close(stdin_fds[0]);

         close(stdin_fds[1]);

#if defined(__ANDROID__) || defined(APPLE_IOS)

         throw ::exception(todo);

#else

// defined(OPENBSD)

         auto pszCommandLine = ansi_dup(scopedstr);

         int iErrNo = 0;
         
	auto stra = command_arguments_from_command_line(pszCommandLine);

//         glob_t gl{};

//	 ::glob(scopedstrCommandLine, 0, nullptr, &gl);

//         char **argv = __allocate_array< char * >(gl.gl_pathc + 1);

	auto p = strdupa_from_command_arguments(stra);

//         memory_copy(argv, gl.gl_pathv, gl.gl_pathc * sizeof(char *));

         p->add(nullptr);

         int iChildExitCode = execvp(p->element_at(0), (char **) p->data());

         if (iChildExitCode == -1)
         {

            iErrNo = errno;

         }

         _exit(iErrNo ? iErrNo : 127);

//#else
/*
         auto pszCommandLine = ansi_dup(scopedstr);

         int iErrNo = 0;

         wordexp_t we{};

         wordexp(scopedstrCommandLine, &we, 0);

         char **argv = __allocate_array< char * >(we.we_wordc + 1);

         memory_copy(argv, we.we_wordv, we.we_wordc * sizeof(char *));

         int iChildExitCode = execvp(argv[0], &argv[0]);

         if (iChildExitCode == -1)
         {

            iErrNo = errno;

         }

         delete[]argv;

         wordfree(&we);

         free(scopedstrCommandLine);

         _exit(iErrNo);
*/
#endif

      }

      close(stdout_fds[1]);

      close(stderr_fds[1]);

      if(scopedstrPipe.has_character())
      {

         close(stdin_fds[0]);

      }

      fcntl(stdout_fds[0], F_SETFL, fcntl(stdout_fds[0], F_GETFL) | O_NONBLOCK);

      fcntl(stderr_fds[0], F_SETFL, fcntl(stderr_fds[0], F_GETFL) | O_NONBLOCK);

      if(scopedstrPipe.has_character())
      {

         fcntl(stdin_fds[1], F_SETFL, fcntl(stdin_fds[1], F_GETFL) | O_NONBLOCK);

      }

      const int buf_size = 4096;

      char buffer[buf_size];

      char chExitCode = 0;
      (void) chExitCode;

      bool bExit = false;

      if (scopedstrPipe.has_character())
      {

         preempt(2_s);

         auto iWrittenByteCount = ::write(stdin_fds[1],  scopedstrPipe.data(), scopedstrPipe.size());

         if(iWrittenByteCount != scopedstrPipe.size())
         {

            warning() <<"Written amount of bytes different from requested one (::acme_posix::node::command_system)";

         }

         ::close(stdin_fds[1]);

      }

      while(true)
      {

         bool bRead = false;

         while(true)
         {

            const ssize_t iOutRead = read(stdout_fds[0], buffer, buf_size);

            if (iOutRead > 0)
            {

               bRead = true;

               string strMessage(buffer, iOutRead);

               strOutput += strMessage;

               if(functionTrace)
               {

                  ::str::get_lines(strOutput, false, [&](auto & str, bool bCarriage)
                  {

                     functionTrace(e_trace_level_information, str, bCarriage);

                  });
                 // functionTrace(e_trace_level_information, strMessage);

               }

               //::str::get_lines(straOutput, strOutput, "I: ", false, &singlelock, pfileLog);

            }

            const ssize_t iErrRead = read(stderr_fds[0], buffer, buf_size);

            if (iErrRead > 0)
            {

               bRead = true;

               string strMessage(buffer, iErrRead);

               strError += strMessage;

//               if(ecommandsystem & e_command_system_inline_log)
//               {
//
//                  fprintf(stderr, "%s", strMessage.c_str());
//
//               }
//
//               ::str::get_lines(straOutput, strError, "E: ", false, &singlelock, pfileLog);

               if(functionTrace)
               {

                  ::str::get_lines(strError, false, [&](auto &str, bool bCarriage)
                  {

                     functionTrace(e_trace_level_error, str, bCarriage);

                  });

               }

            }

            if(iOutRead > 0 || iErrRead > 0)
            {

               bRead = true;

            }
            else
            {

               break;

            }

         }

         if(bRead)
         {

            {

               int status = 0;

               int iWaitPid = waitpid(pid, &status, WNOHANG);

               if (iWaitPid == -1)
               {

                  int iErrorNo = errno;

                  if (iErrorNo != EINTR)
                  {

                     bExit = true;

                  }

               }
               else if (iWaitPid == pid)
               {

                  if (WIFEXITED(status))
                  {

                     iExitCode = WEXITSTATUS(status);

                     bExit = true;

                  }
                  else if (WIFSIGNALED(status))
                  {

                     iExitCode = 128 + WTERMSIG(status);

                     bExit = true;

                  }

               }

            }

            if (!::task_get_run() && !bExit)
            {

               close(stdout_fds[0]);

               close(stderr_fds[0]);

               //close(stdin_fds[1]);

               kill(pid, SIGKILL);

               int iStatus = 0;

               waitpid(pid, &iStatus, 0);

               break;

            }

            if (bExit)
            {

               break;

            }

            if (!bRead && !bExit)
            {

               preempt(25_ms);

            }

         }

      }

      close(stdout_fds[0]);

      close(stderr_fds[0]);

//      if (scopedstrPipe.has_character())
//      {
//
//         ::close(stdin_fds[1]);
//
//      }



//   if(iExitCode != 0)
//   {
//
//      auto estatus = failed_errno_status(iExitCode);
//
//      throw ::exception(estatus);
//
//   }

   if(functionTrace)
   {

      ::str::get_lines(strOutput, true, [&](auto &str, bool bCarriage)
      {

         functionTrace(e_trace_level_information, str, bCarriage);

      });

      ::str::get_lines(strError, true, [&](auto &str, bool bCarriage)
      {

         functionTrace(e_trace_level_error, str, bCarriage);

      });

      //::str::get_lines(straOutput, strOutput, "I: ", true, &singlelock, pfileLog);

      //::str::get_lines(straOutput, strError, "E: ", true, &singlelock, pfileLog);

   }

      return iExitCode;

   }


   int node::command_system(const ::scoped_string & scopedstr,  const ::trace_function & functionTrace, const ::file::path & pathWorkingDirectory, ::e_display edisplay)
   {

      int iExitCode = -1;

      if (functionTrace)
      {

         ::string strOutput;

         ::string strError;

         iExitCode = command_system_memory(scopedstr, false, [functionTrace, &strOutput, &strError](enum_trace_level etracelevel, const void * p, memsize s)
            {

               string strMessage((const char *) p, s);

               if (etracelevel == e_trace_level_information)
               {

                  strOutput += strMessage;

      #if DEEP_LOG_HERE > 6

      #ifdef _DEBUG

      information() << "partial stdout output: \"" << strOutput << "\"";

      #endif

      #endif

                  ::str::get_lines(strOutput, false, [&](auto & str, bool bCarriage)
                  {

                     functionTrace(e_trace_level_information, str, bCarriage);

                  });

               }
               else if (etracelevel == e_trace_level_error)
               {
                  strError += strMessage;

      #if DEEP_LOG_HERE > 6

      #ifdef _DEBUG

                  error() << "partial stderr output: \"" << strError << "\"";

      #endif

      #endif


      //               if(ecommandsystem & e_command_system_inline_log)
      //               {
      //
      //                  fprintf(stderr, "%s", strMessage.c_str());
      //
      //               }
      //
      //               ::str::get_lines(straOutput, strError, "E: ", false, &singlelock, pfileLog);

                  ::str::get_lines(strError, false, [&](auto &str, bool bCarriage)
                  {

                     functionTrace(e_trace_level_error, str, bCarriage);

                  });
               }


            }, pathWorkingDirectory, edisplay);

         ::str::get_lines(strOutput, true, [&](auto &str, bool bCarriage)
         {

            functionTrace(e_trace_level_information, str, bCarriage);

         });

         ::str::get_lines(strError, true, [&](auto &str, bool bCarriage)
         {

            functionTrace(e_trace_level_error, str, bCarriage);

         });

         //::str::get_lines(straOutput, strOutput, "I: ", true, &singlelock, pfileLog);

         //::str::get_lines(straOutput, strError, "E: ", true, &singlelock, pfileLog);

      }
      else
      {

         iExitCode = command_system_memory(scopedstr, false, {}, pathWorkingDirectory, edisplay);

      }

      return iExitCode;

   }


   int node::command_system_memory(const ::scoped_string & scopedstr, bool bInteractive, const ::memory_dump_function & memorydumpfunction, const ::file::path & pathWorkingDirectory, ::e_display edisplay)
   {
   
#if DEEP_LOG_HERE > 6
   
      information() << "acme_posix::node::command_system (1)";
   
#endif

      ::e_status estatus = success;

      int stdout_fds[2] = {};

      int iExitCode = 0;

      int iError = pipe(stdout_fds);

      if (iError != 0)
      {

         auto cerrno = c_errno();

         estatus = cerrno.estatus();

         throw ::exception(estatus);

      }
   
#if DEEP_LOG_HERE > 6
   
      information() << "acme_posix::node::command_system (2)";
   
#endif

      int stderr_fds[2] = {};

      iError = pipe(stderr_fds);

      if (iError != 0)
      {

         auto cerrno = c_errno();
   
         estatus = cerrno.estatus();

         throw ::exception(estatus);

      }

      int stdin_fds[2] = {};
   
      auto range = scopedstr();

      int flagsStdIn = 0;

      if (bInteractive)
      {

         iError = pipe(stdin_fds);

         if (iError != 0)
         {

            auto cerrno = c_errno();

            estatus = cerrno.estatus();

            throw ::exception(estatus);

         }


         // Make stdin non-blocking
         flagsStdIn = fcntl(STDIN_FILENO, F_GETFL, 0);
         if (flagsStdIn == -1) {
            auto cerrno = c_errno();

            estatus = cerrno.estatus();

            throw ::exception(estatus);
         }
         if (fcntl(STDIN_FILENO, F_SETFL, flagsStdIn | O_NONBLOCK) == -1) {
            auto cerrno = c_errno();

            estatus = cerrno.estatus();

            throw ::exception(estatus);
         }

      }

      ::string strExecutable(range.consume_command_line_argument());
//#if !defined(_APPLE_IOS_)
//   char **argv;
//#endif

#if DEEP_LOG_HERE > 6

      information() << "acme_posix::node::command_system (3): executable: " << strExecutable;
   
#endif
   
#if defined(APPLE_IOS)
   
      //argv = nullptr;
   
#else

      auto pszExecutable = ::c::strdup(strExecutable);
  
//  printf("\n\n");
  
//  printf("pszExecutable : %s\n", pszExecutable);
   
      auto pszCommandLine = ansi_dup(scopedstr);
  
#if DEEP_LOG_HERE > 6
  
      information() << "acme_posix::node::command_system (3): command_line: " << pszCommandLine;
  
#endif
 
//  printf("pszCommandLine : %s\n", pszCommandLine);

      int iErrNo = 0;
  
      auto stra = command_arguments_from_command_line(pszCommandLine);

//         glob_t gl{};

//	 ::glob(scopedstrCommandLine, 0, nullptr, &gl);

//         char **argv = __allocate_array< char * >(gl.gl_pathc + 1);

      auto p = strdupa_from_command_arguments(stra);
	
#ifdef _DEBUG

#if DEEP_LOG_HERE > 6
      
      printf("command count: %lld\n", p->size());

      for(int i = 0; i < p->size(); i++)
      {

         printf("command[%d] = : \"%s\"\n", i, p->element_at(i));

      }	
   
#endif

#endif

//         memory_copy(argv, gl.gl_pathv, gl.gl_pathc * sizeof(char *));

      p->add(nullptr);

//         int iChildExitCode = execvp(arga[0], arga.data());

  //       if (iChildExitCode == -1)
    //     {

      //      iErrNo = errno;

        // }

//         delete[]argv;


  
// #if defined(OPENBSD)
/*
   glob_t gl{};

   ::glob(scopedstrCommandLine, 0, nullptr, &gl);

   argv = ___new char * [gl.gl_pathc + 1];

   printf("glob count : %lu\n", gl.gl_pathc);
   
   for(::collection::index i = 0; i < gl.gl_pathc; i++)
   {
      
      auto arg = gl.gl_pathv[i];
      
      argv[i] = arg;
      
      printf("glob path[%lld] : %s\n", i, arg);
      
   }
   
   argv[gl.gl_pathc] = nullptr;
*/
//#else
/*
   auto pszExecutable = ::c::strdup(strExecutable);
   
   auto pszCommandLine = ansi_dup(scopedstr);

   int iErrNo = 0;
   
   wordexp_t we{};

   wordexp(scopedstrCommandLine, &we, 0);

   argv = ___new char * [we.we_wordc + 1];
   
   for(::collection::index i = 0; i < we.we_wordc; i++)
   {
      
      auto arg = we.we_wordv[i];
      
      argv[i] = arg;
      
   }
   
   argv[we.we_wordc] = nullptr;
   
   */
   
//#endif
   
#endif

//   if(scopedstrPipe.has_character())
//   {
//
//      iError = pipe(stdin_fds);
//
//      if (iError != 0)
//      {
//
//         auto cerrno = c_errno();
//
//         estatus = errno_status(iErrNo);
//
//         throw ::exception(estatus);
//
//      }
//
//   }
   
      fcntl(stdout_fds[0], F_SETFD, fcntl(stdout_fds[0], F_GETFD) | FD_CLOEXEC);
      fcntl(stdout_fds[1], F_SETFD, fcntl(stdout_fds[1], F_GETFD) | FD_CLOEXEC);
      fcntl(stderr_fds[0], F_SETFD, fcntl(stderr_fds[0], F_GETFD) | FD_CLOEXEC);
      fcntl(stderr_fds[1], F_SETFD, fcntl(stderr_fds[1], F_GETFD) | FD_CLOEXEC);
      if (bInteractive)
      {
         fcntl(stdin_fds[0], F_SETFD, fcntl(stdin_fds[0], F_GETFD) | FD_CLOEXEC);
         fcntl(stdin_fds[1], F_SETFD, fcntl(stdin_fds[1], F_GETFD) | FD_CLOEXEC);
      }

      string strOutput;

      string strError;

      const char * pszWorkingDirectory = pathWorkingDirectory.has_character() ? pathWorkingDirectory.c_str() : nullptr;

      const pid_t pid = ::fork();

      if (pid < 0)
      {

         auto cerrno = c_errno();

         close(stdout_fds[0]);
         close(stdout_fds[1]);
         close(stderr_fds[0]);
         close(stderr_fds[1]);

         if (bInteractive)
         {
            close(stdin_fds[0]);
            close(stdin_fds[1]);
            fcntl(STDIN_FILENO, F_SETFL, flagsStdIn);
         }

#if !defined(APPLE_IOS)
         free(pszCommandLine);
         free(pszExecutable);
#endif

         throw ::exception(cerrno.estatus());

      }

      if (!pid)
      {

         if (pszWorkingDirectory && ::chdir(pszWorkingDirectory) != 0)
         {
            _exit(errno ? errno : 1);
         }

         if (bInteractive)
         {
            // ---- Child ----
            close(stdin_fds[1]); // child doesn't write to pipe

            // Make pipe read end become child's stdin
            if (dup2(stdin_fds[0], STDIN_FILENO) == -1) {
               perror("dup2");
               _exit(1);
            }
            close(stdin_fds[0]);
         }

         while ((dup2(stdout_fds[1], STDOUT_FILENO) == -1) && (errno == EINTR))
         {
            
         }
   
         while ((dup2(stderr_fds[1], STDERR_FILENO) == -1) && (errno == EINTR))
         {
            
         }

//      if(scopedstrPipe.has_character())
//      {
//
//         while ((dup2(stdin_fds[0], STDIN_FILENO) == -1) && (errno == EINTR))
//         {}
//
//      }

         close(stdout_fds[0]);

         close(stdout_fds[1]);

         close(stderr_fds[0]);

         close(stderr_fds[1]);
//
//      close(stdin_fds[0]);

      //close(stdin_fds[1]);

#if defined(__ANDROID__) || defined(APPLE_IOS)

         throw ::exception(todo);

#else

//printf("executable: %s\n", pszExecutable);

////auto pIter = p;

//for(auto pIter : *p)
//{
   
//   if(pIter)
//   {
   
//      printf("arguments: %s\n", pIter);
      
//   }
   
//}

         int iChildExitCode = execvp(pszExecutable, (char **) p->data());

         if (iChildExitCode == -1)
         {

            iErrNo = errno;

         }

         _exit(iErrNo ? iErrNo : 127);

#endif

      }

#if !defined(APPLE_IOS)
      free(pszCommandLine);
      free(pszExecutable);
#endif

      close(stdout_fds[1]);

      close(stderr_fds[1]);

    if(bInteractive)
    {

      close(stdin_fds[0]);

   }

   
      fcntl(stdout_fds[0], F_SETFL, fcntl(stdout_fds[0], F_GETFL) | O_NONBLOCK);

      fcntl(stderr_fds[0], F_SETFL, fcntl(stderr_fds[0], F_GETFL) | O_NONBLOCK);

   if(bInteractive)
   {

      fcntl(stdin_fds[1], F_SETFL, fcntl(stdin_fds[1], F_GETFL) | O_NONBLOCK);

   }

      const int buf_size = 4096;

      char buffer[buf_size];

      char chExitCode = 0;
      (void) chExitCode;

      bool bExit = false;

//   if (scopedstrPipe.has_character())
//   {
//
//      preempt(2_s);
//
//      auto iWrittenByteCount = ::write(stdin_fds[1],  scopedstrPipe.data(), scopedstrPipe.size());
//
//      if(iWrittenByteCount != scopedstrPipe.size())
//      {
//
//         warning() <<"Written amount of bytes different from requested one (::acme_posix::node::command_system)";
//
//      }
//
//      ::close(stdin_fds[1]);
//
//   }
      // Open output file in binary-safe mode
      // (On Unix, O_BINARY is unnecessary; bytes are not translated.)
      // int outfd = open("capture.bin", O_WRONLY | O_CREAT | O_TRUNC, 0644);
      // if (outfd == -1) {
      //    perror("open");
      //    close(pipefd[1]);
      //    return 1;
      // }
      //
      unsigned char buf[4096];
      //ssize_t n;

      while(true)
      {

         if(!::task_get_run() && !bExit)
         {

            close(stdout_fds[0]);

            close(stderr_fds[0]);

            //close(stdin_fds[1]);

            kill(pid, SIGKILL);

            int iStatus = 0;

            waitpid(pid, &iStatus, 0);

            break;

         }

         bool bRead = false;

         while(true)
         {

            const ssize_t iOutRead = read(stdout_fds[0], buffer, buf_size);

            if (iOutRead > 0)
            {

               bRead = true;

               if (memorydumpfunction)
               {

                  memorydumpfunction(e_trace_level_information, buffer, iOutRead);

               }

//                string strMessage(buffer, iOutRead);
//
//                strOutput += strMessage;
//
// #if DEEP_LOG_HERE > 6
//
// #ifdef _DEBUG
//
//                information() << "partial stdout output: \"" << strOutput << "\"";
//
// #endif
//
// #endif
//
//                if(functionTrace)
//                {
//
//                   ::str::get_lines(strOutput, false, [&](auto & str, bool bCarriage)
//                   {
//
//                      functionTrace(e_trace_level_information, str, bCarriage);
//
//                   });
//               // functionTrace(e_trace_level_information, strMessage);
//
//                }

            //::str::get_lines(straOutput, strOutput, "I: ", false, &singlelock, pfileLog);

            }

            const ssize_t iErrRead = read(stderr_fds[0], buffer, buf_size);

            if (iErrRead > 0)
            {

               bRead = true;

               if (memorydumpfunction)
               {

                  memorydumpfunction(e_trace_level_error, buffer, iErrRead);

               }

            }

            if(iOutRead > 0 || iErrRead > 0)
            {

               bRead = true;

            }
            else
            {

               break;

            }

         }

         if(bExit)
         {

#if DEEP_LOG_HERE > 6
         
            informationf("waitpid: exiting waitpid loop (1)");
         
#endif

            break;

         }

         if (bInteractive)
         {

            for (;;) {
               struct pollfd pfd = {
                  .fd = STDIN_FILENO,
                  .events = POLLIN | POLLHUP
              };

               int pr = poll(&pfd, 1, 10); // wait up to 10 ms
               if (pr == -1) {
                  throw ::exception(error_failed);
               }

               if (pr == 0) {
                  // timeout: no input yet
                  //printf("no data yet...\n");
                  //continue;
                  break;
               }

               if (pfd.revents & POLLIN) {
                  for (;;) {
                     ssize_t n = read(STDIN_FILENO, buf, sizeof(buf));

                     if (n > 0) {

                        ssize_t total;
                        // // Write to file
                        // total = 0;
                        // while (total < n) {
                        //    ssize_t w = write(outfd, buf + total, n - total);
                        //    if (w == -1) {
                        //       perror("write file");
                        //       close(outfd);
                        //       close(pipefd[1]);
                        //       waitpid(pid, NULL, 0);
                        //       return 1;
                        //    }
                        //    total += w;
                        // }

                        // Write same bytes to child stdin via pipe
                        total = 0;
                        while (total < n) {
                           ssize_t w = write(stdin_fds[1], buf + total, n - total);
                           if (w == -1) {
                              //perror("write pipe");
                              //close(outfd);
                              //close(stdin_fds[1]);
                              //waitpid(pid, NULL, 0);
                              //return 1;
                              break;

                           }

                           total += w;

                        }
                     } else if (n == 0) {
                        // EOF
                        // printf("\nEOF\n");
                        // return 0;
                        break;
                     } else {
                        if (errno == EAGAIN || errno == EWOULDBLOCK) {
                           // no more data available right now
                           break;
                        } else if (errno == EINTR) {
                           // interrupted by signal, retry read
                           continue;
                        } else {
                           //perror("read");
                           //return 1;
                           throw ::exception(error_failed);
                        }
                     }
                  }
               }

               if (pfd.revents & POLLHUP) {
                  // input source closed
                  //printf("\nstdin closed\n");
                  //return 0;
                  break;
               }
            }

            // while ((n = read(STDIN_FILENO, buf, sizeof(buf))) > 0)
            // {
            //
            //    ssize_t total;
            //    // // Write to file
            //    // total = 0;
            //    // while (total < n) {
            //    //    ssize_t w = write(outfd, buf + total, n - total);
            //    //    if (w == -1) {
            //    //       perror("write file");
            //    //       close(outfd);
            //    //       close(pipefd[1]);
            //    //       waitpid(pid, NULL, 0);
            //    //       return 1;
            //    //    }
            //    //    total += w;
            //    // }
            //
            //    // Write same bytes to child stdin via pipe
            //    total = 0;
            //    while (total < n) {
            //       ssize_t w = write(stdin_fds[1], buf + total, n - total);
            //       if (w == -1) {
            //          //perror("write pipe");
            //          //close(outfd);
            //          //close(stdin_fds[1]);
            //          //waitpid(pid, NULL, 0);
            //          //return 1;
            //          break;
            //
            //       }
            //
            //       total += w;
            //
            //    }
            //
            // }

         }

         {

            int status = 0;

            int iWaitPid = waitpid(pid, &status, WNOHANG);

            if(iWaitPid == -1)
            {
               
               int iErrorNo = errno;

   #if DEEP_LOG_HERE > 6

               information("waitpid -1 error errno={} (\"{}\")", iErrorNo, strerror(iErrorNo));
               
   #endif

               if(iErrorNo != EINTR)
               {

                  bExit = true;

               }

            }
            else if(iWaitPid == 0)
            {
				
	#if DEEP_LOG_HERE > 6
               
               information("waitpid 0  child didn't exit yet");
               
   #endif
			
			}
            else
            {
               
   #if DEEP_LOG_HERE > 6
               
               informationf("waitpid: iWaitPid=%d, pid=%d", iWaitPid, pid);
               
   #endif

               if (WIFEXITED(status))
               {

                  iExitCode = WEXITSTATUS(status);
                  
   #if DEEP_LOG_HERE > 6
                  
                  informationf("exit_code: status=%d, iExitCode=%d", status, iExitCode);
                  
   #endif

                  bExit = true;

               }
               else if (WIFSIGNALED(status))
               {

                  iExitCode = 128 + WTERMSIG(status);

                  bExit = true;

               }

            }

         }

         if(!bRead && !bExit)
         {
            
   #if DEEP_LOG_HERE > 6
            
            informationf("waitpid: preempting for 25_ms");
            
   #endif

            preempt(25_ms);

         }

      }
   
#if DEEP_LOG_HERE > 6
         
      informationf("waitpid: preempting for 25_ms");
         
#endif
   

      close(stdout_fds[0]);

      close(stderr_fds[0]);

     if (bInteractive)
      {

         ::close(stdin_fds[1]);

      }

      if (bInteractive)
      {

         if (fcntl(STDIN_FILENO, F_SETFL, flagsStdIn) == -1)
         {

            auto cerrno = c_errno();

            estatus = cerrno.estatus();

            throw ::exception(estatus);
         }


      }

      //close(outfd);


//   if(iExitCode != 0)
//   {
//
//      auto estatus = failed_errno_status(iExitCode);
//
//      throw ::exception(estatus);
//
//   }



      return iExitCode;

   }


   int node::pty2(const ::string_array_base & straCommands)
   {

      pty_process proc;


      //proc.add_command_line("echo 'hello from PtyProcess'");
      //proc.add_command_line("pwd");
      //proc.add_command_line("ls");

      for (auto & strCommandLine : straCommands)
      {

         proc.add_command_line(strCommandLine);

      }


      if (!proc.open()) {
         throw ::exception(error_failed, "spawn");
      }

      if (!proc.set_nonblocking(true)) {
         throw ::exception(error_failed, "set_nonblocking");
      }

      proc.run();

      auto iExitCode =proc.m_iExitCode;

      // std::cout << "\n\n========== SUMMARY ==========\n";
      // std::cout << "Exit code: " << exit_code << "\n";
      // std::cout << "\n--- Captured merged PTY output ---\n";
      // std::cout << captured << "\n";

      return iExitCode;

   }


   void node::launch_process(const ::scoped_string & scopedstr)
   {
   
#if DEEP_LOG_HERE > 6
   
      information() << "acme_posix::node::launch_process (1)";
   
#endif

      
      auto range = scopedstr();
      
      ::string strExecutable(range.consume_command_line_argument());

#if DEEP_LOG_HERE > 6

      information() << "acme_posix::node::launch_process (2): executable: " << strExecutable;
   
#endif
   
      auto pszExecutable = ::c::strdup(strExecutable);

      auto stra = command_arguments_from_command_line(scopedstr);

      auto p = strdupa_from_command_arguments(stra);
	
#ifdef _DEBUG

#if DEEP_LOG_HERE > 6
      
      printf("command count: %lld\n", p->size());

      for(int i = 0; i < p->size(); i++)
      {

         printf("command[%d] = : \"%s\"\n", i, p->element_at(i));

      }	
   
#endif

#endif

      p->add(nullptr);

      const pid_t pid = ::fork();

      if (!pid)
      {

#if defined(__ANDROID__) || defined(APPLE_IOS)

         __UNREFERENCED_PARAMETER(pszExecutable);
         
         throw ::exception(todo);

#else

         setsid();

         int iChildExitCode = execvp(pszExecutable, (char **) p->data());

         if (iChildExitCode == -1)
         {

            iChildExitCode = errno;

         }

         _exit(iChildExitCode ? iChildExitCode : 127);

#endif

      }

   }


   ::file::path node::library_file_name(const ::scoped_string& scopedstr)
   {

      return "lib" + scopedstr + ".so";

   }


   int node::posix_shell_command(const ::scoped_string& scopedstrCommand, enum_posix_shell eposixshell, const trace_function& tracefunction)
   {

      try
      {

         ::string strUnixShell;

#if defined(FREEBSD)

		strUnixShell = "/usr/local/bin/bash";

#elif defined(OPENBSD)

        strUnixShell = "/bin/ksh";

#elif defined(NETBSD)

         strUnixShell = "/bin/sh";

#else

         strUnixShell = "/bin/bash";

#endif

         ::string strCommand;

         ::string strCommandInner;

         strCommandInner = scopedstrCommand.as_string().c_str();

         strCommandInner.find_replace("\\", "\\\\");

         strCommandInner.find_replace("\"", "\\\"");

         strCommand.formatf("\"%s\" -c \"%s\"", strUnixShell.c_str(), strCommandInner.c_str());
         
#ifdef _DEBUG
         
         informationf("acme_posix::node::unix_shell_command command: %s", strCommand.c_str());
         
#endif

         auto iExitCode = this->command_system(strCommand, tracefunction);

         return iExitCode;

      }
      catch (...)
      {

      }

      return -1;

   }

   
   bool node::is_executable_in_path(const ::scoped_string &scopedstr)
   {
      
      ::string strOut;

      ::string strErr;
   
      int iExitCode = get_posix_shell_command_output(strOut, strErr, "command -v " + scopedstr, e_posix_shell_system_default);
      
      information() << "command -v : " << scopedstr << " output => " << strOut;
      
      if(iExitCode != 0 || strOut.is_empty())
      {
         
         return false;
         
      }
      
      return true;
      
   }


   bool node::has_command(const ::scoped_string& scopedstrCommand)
   {

      return has_posix_shell_command(scopedstrCommand);

   }



   void node::detached_command(const ::scoped_string & scopedstrCommand, const ::file::path & pathLog)
   {
      // Keep the complete shell program in argv[2]. Re-parsing nested double
      // quotes through command_system used to leave nohup without a command.
      ::string strScript = "nohup " + ::string(scopedstrCommand);
      if (pathLog.has_character())
      {
         ::string strLog(pathLog);
         strLog.find_replace("'", "'\\''");
         strScript += " > '" + strLog + "' 2>&1";
      }
      else
      {
         strScript += " > /dev/null 2>&1";
      }
      strScript += " < /dev/null &";
      char * argv[] = {const_cast<char *>("/bin/sh"), const_cast<char *>("-c"),
         const_cast<char *>(strScript.c_str()), nullptr};
      pid_t pid;
      int result = posix_spawn(&pid, argv[0], nullptr, nullptr, argv, ::system()->m_envp);
      if (result != 0)
      {
         throw ::exception(error_failed, "Could not spawn detached command shell");
      }
      int status = 0;
      pid_t waited;
      do
      {
         waited = waitpid(pid, &status, 0);
      } while (waited < 0 && errno == EINTR);
      if (waited < 0 || !WIFEXITED(status) || WEXITSTATUS(status) != 0)
      {
         throw ::exception(error_failed, "Detached command shell failed");
      }
   }


   bool node::_is_code_exe_user_path_environment_variable_ok(::string* pstrCorrectPath, const_char_pointer pszPath)
   {

      information() << "_is_code_exe_user_path_environment_variable_ok";

      ::string strEnvironmentVariable;

      if(::is_null(pszPath))
      {

         strEnvironmentVariable = get_environment_variable("PATH");

         pszPath = strEnvironmentVariable.c_str();

      }

      information() << "PATH : " << pszPath;

      bool bChanged = false;

      auto pathHomeBin = directory_system()->home() / "bin";

      auto pathToolBin = path_system()->tool_folder_path() / "bin";

// #if defined(MACOS)

//       auto pathToolBin = directory_system()->home() / "workspace/operating_system/tool-macos/bin";

// #else

//       auto pathToolBin = directory_system()->home() / "cmake/operating_system/tool-" OPERATING_SYSTEM_NAME "/bin";

// #endif

      ::string_array_base straPath;

      straPath.explode(":", pszPath);

      ::string strPath = pszPath;

      if (!straPath.contains(pathHomeBin))
      {

         strPath += ":" + pathHomeBin;

         bChanged = true;

      }

      if (!straPath.contains(pathToolBin))
      {

         strPath += ":" + pathToolBin;

         bChanged = true;

      }

      if (!bChanged)
      {

         return true;

      }

      if (::is_set(pstrCorrectPath))
      {

         *pstrCorrectPath = strPath;

      }

      return false;

   }




   bool node::_is_jetbrains_clion_installed()
   {

      ::file::listing_base listing;

      auto pathJetbrains = directory_system()->home() / ".config/JetBrains";

      listing.set_folder_listing(pathJetbrains);

      directory_system()->enumerate(listing);

      for(auto & path : listing)
      {
         if(path.name().case_insensitive_begins("CLion"))
         {

            return true;

         }
      }

      return false;

   }


   bool node::_is_git_credential_manager_installed()
   {

      if(!node().has_posix_shell_command("git-credential-manager"))
      {

         return false;

      }

      return true;

   }

#if defined(WINDOWS_DESKTOP) || defined(MACOS) || defined(LINUX)


   bool node::_is_smart_git_installed()
   {

      // ::file::listing_base listing;
      //
      // auto pathAppData = directory_system()->home() / ".config/smartgit";
      //
      // listing.set_folder_listing(pathAppData);
      //
      // directory_system()->enumerate(listing);
      //
      // for(auto & path : listing)
      // {
      //    auto pathPreferences = path / "preferences.yml";
      //
      //    if(file_system()->exists(pathPreferences))
      //    {
      //
      //       return true;
      //
      //    }
      //
      // }

      auto pathApp = directory_system()->home() / "application_opt/syntevo/smartgit";

      auto pathSmartGitSh  = pathApp / "bin/smartgit.sh";

      bool bInstalled = file()->exists(pathSmartGitSh);

      return bInstalled;

   }


#endif


   int node::synchronous_posix_terminal(const ::scoped_string& scopedstrCommand, enum_posix_shell eposixshell, const trace_function& tracefunction)
   {

      auto edesktop = ::windowing::get_eoperating_ambient();

      ::string strCommand(scopedstrCommand);

      int iExitCode = -1;

      if(edesktop == ::windowing::e_operating_ambient_xfce
              || edesktop == ::windowing::e_operating_ambient_kde)
      {

         strCommand.find_replace("\\", "\\\\");

         strCommand.find_replace("\"", "\\\"");

         strCommand.find_replace("\n", "\\n");

         iExitCode = this->command_system(
                 "xterm -e bash -c \"" + strCommand+"\"",
                 tracefunction);

      }
//      else if(edesktop == ::user::e_operating_ambient_kde)
//      {
//
//         strCommand.find_replace("\\", "\\\\");
//
//         strCommand.find_replace("\"", "\\\"");
//
//         iExitCode = this->command_system(
//                 "konsole -e /bin/bash -c \"" + strCommand + "\"",
//                 tracefunction);
//
//      }
      else
      {
         int iTryInstallGnomeTerminal = 0;

         while (true)
         {

            if (system()->is_operating_system_package_installed("gnome-terminal"))
            {

               break;

            }

            if (iTryInstallGnomeTerminal >= 3)
            {

               return -1;

            }

            iTryInstallGnomeTerminal++;

            if (system()->is_operating_system_package_installed("ptyxis"))
            {

               printf_line("gnome-terminal isn't installed");

               printf_line("going to try to install gnome-terminal");

               auto strInstallCommand = system()->install_operating_system_packages_command_line({"gnome-terminal"});

               strInstallCommand.find_replace("\\", "\\\\");

               strInstallCommand.find_replace("\"", "\\\"");

               strInstallCommand.find_replace("\n", "\\n");

               auto pathFolder = directory()->home()/".tmp";

               directory_system()->create(pathFolder);

               ::string strName;

               strName.format("installing_gnome-terminal_{}.txt", datetime()->date_time_text_for_file());

               auto pathExitCode = pathFolder / strName;

               class ::time timeStart;

               timeStart.Now();

               iExitCode = this->command_system(
               "ptyxis -- bash -c \"" + strInstallCommand+"; exitcode=$?; echo $exitcode > '" + pathExitCode +"'\"",
                       tracefunction);

               while (timeStart.elapsed() < 1_min)
               {

                  ::string strExitCode = file()->as_string(pathExitCode);

                  if (strExitCode.has_character())
                  {

                     break;

                  }

               }


            }

         }

         strCommand.find_replace("\\", "\\\\");

         strCommand.find_replace("\"", "\\\"");

         strCommand.find_replace("\n", "\\n");

         iExitCode = this->command_system(
                 "gnome-terminal --wait -- /bin/bash -c \"" + strCommand + "\"",
                 tracefunction);

      }

      return iExitCode;

   }


   bool node::_is_google_chrome_installed()
   {

      bool bInstalled = has_posix_shell_command("google-chrome");

      return bInstalled;

   }


   bool node::_is_visual_studio_code_installed()
   {

      bool bInstalled = has_posix_shell_command("code");

      return bInstalled;

   }


   // bool node::_is_dropbox_installed()
   // {
   //
   //    if (!m_bDropboxCalculated)
   //    {
   //
   //       calculate_dropbox_installed();
   //
   //    }
   //
   //    return m_bDropbox;
   //
   // }

//    void node::do_windowing_factory()
//    {
//
//       ::platform::node::do_windowing_factory();
//
// //       auto edesktop = get_eoperating_ambient();
// //
// //       if(edesktop == user::e_operating_ambient_kde)
// //       {
// //
// //          auto pfactory = system()->factory("windowing_system", "kde5");
// //
// //          pfactory->merge_to_global_factory();
// //
// //       }
// //       else
// //       {
// //
// // #ifdef HAS_GTK3
// //
// //          auto pfactory = system()->factory("windowing_system", "gtk3");
// //
// //          pfactory->merge_to_global_factory();
// //
// // #else
// //
// //          auto pfactory = system()->factory("windowing_system", "gtk4");
// //
// //          pfactory->merge_to_global_factory();
// //
// // #endif
// //
// //       }
//
//    }


   void node::on_system_main()
   {
      if (::system()->is_console())
      {

         application()->main();

      }
      else
      {

         // if(system()->m_htask == ::current_htask())
         // {
         //
         //    system()->m_htask = nullptr;
         //
         // }
         //
         // if(system()->m_itask == ::current_itask())
         // {
         //
         //    system()->m_itask = nullptr;
         //
         // }
         //
         // system()->branch_synchronously();

         //system()->acme_windowing()->windowing_application_main_loop();

         auto pacmewindowing = ::system()->acme_windowing();

         pacmewindowing->call_main();



      }
   }

   ::string node::default_component_implementation(const ::scoped_string & scopedstrComponentName)
   {

      if(scopedstrComponentName == "nano_graphics")
      {
         
#if defined(__APPLE__)
         
         return "quartz2d";
         
#else

         return "cairo";
         
#endif

      }
      else if(scopedstrComponentName == "nano_http")
      {
         
#ifdef CUBE

#if defined(LINUX) || defined(__BSD__) || defined(__SUNOS__)

         return "command_line";
         
#endif

#endif
         
         return "libcurl";

      }
      else if(scopedstrComponentName == "nano_idn")
      {
         
         return "libidn";

      }
      else if(scopedstrComponentName == "nano_compress")
      {
         
#ifdef CUBE

#if defined(LINUX) || defined(__BSD__) || defined(__SUNOS__)

         return "command_line";
         
#endif

#endif
         
         return "zlib";

      }

      return ::platform::node::default_component_implementation(scopedstrComponentName);

   }

   //https://stackoverflow.com/questions/27914311/get-computer-name-and-logged-user-name
//#include <unistd.h>
//#include <limits.h>
   ::string node::get_computer_name()
   {
      char hostname[HOST_NAME_MAX * 4];
      //char username[LOGIN_NAME_MAX];
      int error = gethostname(hostname, sizeof(hostname));

      if (error)
      {

return{};

      }

      return hostname;

   }


   ::string node::system_name()
   {

      return _uname_system();

   }
   
   
   ::string node::system_release()
   {

      return _uname_release();

   }


   ::string node::system_architecture()
   {

      return _uname_machine();

   }


   ::string node::dynamic_library_prefix()
   {

      return "lib";

   }


   ::string node::dynamic_library_suffix()
   {

      return ".so";

   }


   ::file::path node::posix_find_executable(const ::scoped_string & scopedstrCommand)
   {

      ::string strCommand(scopedstrCommand);

      if (strCommand.is_empty())
      {

         return {};

      }

      auto is_executable_file = [](const ::string & strCandidate) -> bool
      {

         if (strCandidate.is_empty())
         {

            return false;

         }

         struct stat st{};

         if (::stat(strCandidate.c_str(), &st) != 0 || !S_ISREG(st.st_mode))
         {

            return false;

         }

         return ::access(strCandidate.c_str(), X_OK) == 0;

      };

      if (strCommand.contains('/'))
      {

         return is_executable_file(strCommand) ? ::file::path(strCommand) : ::file::path();

      }

      auto pathFound = command_find_path(strCommand);

      ::string strFound(pathFound);

      if (strFound.contains('/') && is_executable_file(strFound))
      {

         return pathFound;

      }

      static const char * const pszFallbackDirs[] = {
         "/usr/local/bin",
         "/usr/bin",
         "/bin",
         "/usr/X11R6/bin"
      };

      for (auto pszDir : pszFallbackDirs)
      {

         ::file::path pathCandidate(pszDir);

         pathCandidate /= strCommand;

         ::string strCandidate(pathCandidate);

         if (is_executable_file(strCandidate))
         {

            return pathCandidate;

         }

      }

      return {};

   }


   bool node::posix_try_open_internet_link(const ::scoped_string & scopedstrUrl, const ::scoped_string & scopedstrProfile, const ::string_array_base & straBrowsers)
   {

      ::string strUrl(scopedstrUrl);

      information() << "posix_try_open_internet_link trying to open url : " << strUrl;

      for (auto & browser : straBrowsers)
      {

         information() << "trying browser : " << browser;

         auto path = posix_find_executable(browser);

         if (path.has_character())
         {

            ::string strPath(path);

            information() << "found browser : " << browser << " at path : " << strPath;

#if !defined(__ANDROID__) && !defined(APPLE_IOS)

            char * argv[] = {
               const_cast < char * >(strPath.c_str()),
               const_cast < char * >(strUrl.c_str()),
               nullptr
            };

            pid_t pid = ::fork();

            if (pid == 0)
            {

               ::setsid();

               ::execv(strPath.c_str(), argv);

               ::_exit(127);

            }

            if (pid > 0)
            {

               return true;

            }

            warning() << "posix_try_open_internet_link failed to fork for " << strPath << " (errno=" << errno << ")";

#else

            if (command_system(strPath + " " + strUrl) == 0)
            {

               return true;

            }

#endif

         }
         else
         {

            information() << "Couldn't find browser : " << browser;

         }

      }

      warning() << "posix_try_open_internet_link failed to find a browser to open internet link : " << strUrl;

      return false;

   }
::string node::get_current_operating_system_name()
{

#if defined(LINUX) || defined(__linux__)

   auto mapOsRelease =
      read_os_release();

   auto strPrettyName =
      os_release_value(
         mapOsRelease,
         "PRETTY_NAME");

   if (strPrettyName.has_character())
   {

      return strPrettyName;

   }

   auto strName =
      os_release_value(
         mapOsRelease,
         "NAME");

   auto strVersionId =
      os_release_value(
         mapOsRelease,
         "VERSION_ID");

   if (strName.has_character())
   {

      if (strVersionId.has_character())
      {

         return ::format(
            "{} {}",
            strName,
            strVersionId);

      }

      return strName;

   }

#endif

   struct utsname information;

   if (!get_uname_information(information))
   {

#if defined(FREEBSD) || defined(__FreeBSD__)

      return "FreeBSD";

#elif defined(LINUX) || defined(__linux__)

      return "Linux";

#else

      return "Unix";

#endif

   }

#if defined(FREEBSD) || defined(__FreeBSD__)

   return ::format(
      "{} {}",
      information.sysname,
      information.release);

#else

   return information.sysname;

#endif

}


::string node::get_more_operating_system_version_information()
{

   struct utsname information;

   const bool bHasUname =
      get_uname_information(information);

#if defined(LINUX) || defined(__linux__)

   auto mapOsRelease =
      read_os_release();

   auto strVersion =
      os_release_value(
         mapOsRelease,
         "VERSION");

   auto strVersionId =
      os_release_value(
         mapOsRelease,
         "VERSION_ID");

   auto strBuildId =
      os_release_value(
         mapOsRelease,
         "BUILD_ID");

   ::string strInformation;

   if (strVersion.has_character())
   {

      strInformation =
         ::format(
            "Version {}",
            strVersion);

   }
   else if (strVersionId.has_character())
   {

      strInformation =
         ::format(
            "Version {}",
            strVersionId);

   }

   if (strBuildId.has_character())
   {

      if (strInformation.has_character())
      {

         strInformation += "; ";

      }

      strInformation +=
         ::format(
            "Build {}",
            strBuildId);

   }

   if (bHasUname)
   {

      if (strInformation.has_character())
      {

         strInformation += "; ";

      }

      strInformation +=
         ::format(
            "Kernel {}; Architecture {}",
            information.release,
            information.machine);

   }

   if (strInformation.is_empty())
   {

      return "Linux version information unavailable";

   }

   return strInformation;


#elif defined(FREEBSD) || defined(__FreeBSD__)


   int iOsReleaseDate = 0;

   size_t sizeOsReleaseDate =
      sizeof(iOsReleaseDate);

   const bool bHasOsReleaseDate =
      sysctlbyname(
         "kern.osreldate",
         &iOsReleaseDate,
         &sizeOsReleaseDate,
         nullptr,
         0) == 0;

   if (bHasUname && bHasOsReleaseDate)
   {

      return ::format(
         "Release {}; OSRELDATE {}; Architecture {}; Kernel {}",
         information.release,
         iOsReleaseDate,
         information.machine,
         normalized_uname_version(
            information.version));

   }

   if (bHasUname)
   {

      return ::format(
         "Release {}; Architecture {}; Kernel {}",
         information.release,
         information.machine,
         normalized_uname_version(
            information.version));

   }

   if (bHasOsReleaseDate)
   {

      return ::format(
         "OSRELDATE {}",
         iOsReleaseDate);

   }

   return "FreeBSD version information unavailable";


#else


   if (!bHasUname)
   {

      return
         "Operating system version information unavailable";

   }

   return ::format(
      "Release {}; Version {}; Architecture {}",
      information.release,
      normalized_uname_version(
         information.version),
      information.machine);


#endif

}


memsize node::get_current_memory_usage()
{

#if defined(LINUX) || defined(__linux__)

   ::string strStatm;

   try
   {

      strStatm =
         file()->as_string(
            "/proc/self/statm");

   }
   catch (...)
   {

      return 0;

   }

   if (strStatm.is_empty())
   {

      return 0;

   }

   unsigned long long ullVirtualPages = 0;
   unsigned long long ullResidentPages = 0;

   const int iScanned =
      sscanf(
         strStatm,
         "%llu %llu",
         &ullVirtualPages,
         &ullResidentPages);

   if (iScanned != 2)
   {

      return 0;

   }

   const long lPageSize =
      sysconf(_SC_PAGESIZE);

   if (lPageSize <= 0)
   {

      return 0;

   }

   return static_cast<memsize>(
      static_cast<::u64>(ullResidentPages)
      * static_cast<::u64>(lPageSize));


#elif defined(FREEBSD) || defined(__FreeBSD__)


   struct kinfo_proc processInformation;

   zero(processInformation);

   size_t sizeProcessInformation =
      sizeof(processInformation);

   int iaMib[] =
   {
      CTL_KERN,
      KERN_PROC,
      KERN_PROC_PID,
      static_cast<int>(getpid())
   };

   if (sysctl(
         iaMib,
         sizeof(iaMib) / sizeof(iaMib[0]),
         &processInformation,
         &sizeProcessInformation,
         nullptr,
         0) != 0)
   {

      return 0;

   }

   if (sizeProcessInformation == 0)
   {

      return 0;

   }

   const long lPageSize =
      sysconf(_SC_PAGESIZE);

   if (lPageSize <= 0)
   {

      return 0;

   }

   return static_cast<memsize>(
      static_cast<::u64>(
         processInformation.ki_rssize)
      * static_cast<::u64>(lPageSize));


#else


   return 0;


#endif

}

} // namespace acme_posix


::string string_expand_environment_variables(const ::scoped_string & scopedstr);


::string __expand_environment_variables(const ::scoped_string & scopedstr)
{
 
   ::string str(scopedstr);
   
   auto strExpanded = string_expand_environment_variables(str);
   
   return strExpanded;

}
