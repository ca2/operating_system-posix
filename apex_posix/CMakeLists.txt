cmake_minimum_required(VERSION 3.16)
project(apex_posix CXX)


message(STATUS "Project: ${PROJECT_NAME}")

if(CMAKE_SYSTEM_NAME STREQUAL "SunOS" OR CMAKE_SYSTEM_NAME STREQUAL "Haiku")
    # Application startup on these platforms requires the System V IPC factories.
    set(INTERPROCESS_COMMUNICATION_SYSTEM_5 ON)
endif()


list(APPEND library_source
        _.h
        _.cpp
        _factory.cpp
        platform.cpp
        platform.h
        node.cpp
        node.h
        #os_context.cpp
        #os_context.h
        #system_color.cpp
        #system_time.cpp
        )


if (${FILE_SYSTEM_INOTIFY})


	message(STATUS "Project: ${PROJECT_NAME} FILE_SYSTEM_INOTIFY")

    list(APPEND library_source
            inotify/watcher.cpp
            inotify/watcher.h
            inotify/watch.cpp
            inotify/watch.h
            )


endif ()


if (${FILE_SYSTEM_KQUEUE})


	message(STATUS "Project: ${PROJECT_NAME} FILE_SYSTEM_KQUEUE")

    list(APPEND library_source
            kqueue/watcher.cpp
            kqueue/watcher.h
            kqueue/watch.cpp
            kqueue/watch.h
            )


endif ()


if (${INTERPROCESS_COMMUNICATION_SYSTEM_5})

    list(APPEND library_source
            system_5/interprocess_base.cpp
            system_5/interprocess_base.h
            system_5/interprocess_caller.cpp
            system_5/interprocess_caller.h
            system_5/interprocess_target.cpp
            system_5/interprocess_target.h
            )

endif ()


if (${POSIX_SPAWN})


    list(APPEND library_source
            posix_spawn/process_process.cpp
            posix_spawn/process_process.h)


endif ()


list(APPEND library_references acme acme_posix apex)


add_library(${PROJECT_NAME} SHARED ${library_source})
add_library(static_${PROJECT_NAME} STATIC ${library_source})


if (${FILE_SYSTEM_INOTIFY})


    target_compile_definitions(apex_posix PRIVATE FILE_SYSTEM_INOTIFY)
    target_compile_definitions(static_apex_posix PRIVATE FILE_SYSTEM_INOTIFY)


endif ()


if (${FILE_SYSTEM_KQUEUE})


    target_compile_definitions(apex_posix PRIVATE FILE_SYSTEM_KQUEUE)
    target_compile_definitions(static_apex_posix PRIVATE FILE_SYSTEM_KQUEUE)


endif ()


if (${INTERPROCESS_COMMUNICATION_SYSTEM_5})

    target_compile_definitions(apex_posix PRIVATE INTERPROCESS_COMMUNICATION_SYSTEM_5)
    target_compile_definitions(static_apex_posix PRIVATE INTERPROCESS_COMMUNICATION_SYSTEM_5)

endif ()


if (${POSIX_SPAWN})

    target_compile_definitions(apex_posix PRIVATE POSIX_SPAWN)
    target_compile_definitions(static_apex_posix PRIVATE POSIX_SPAWN)

endif ()


if (${USE_PRECOMPILED_HEADER})

    target_precompile_headers(${PROJECT_NAME} PRIVATE platform.h)
    target_precompile_headers(static_${PROJECT_NAME} PRIVATE platform.h)

endif ()


set_target_properties(apex_posix PROPERTIES LINKER_LANGUAGE CXX)


if(${WIN32})




   if(MSVC)


      target_compile_options(${PROJECT_NAME} PRIVATE    "/MD$<$<CONFIG:Debug>:d>")
      target_link_options(${PROJECT_NAME} PRIVATE    "/DEFAULTLIB:msvcrt$<$<CONFIG:Debug>:d>")
      target_link_options(${PROJECT_NAME} PRIVATE    "/SUBSYSTEM:WINDOWS")
      target_link_options(${PROJECT_NAME} PRIVATE    "/bigobj")
      target_link_options(${PROJECT_NAME} PRIVATE    "/IMPLIB:${LIBRARY_OUTPUT_PATH}/${PROJECT_NAME}.lib")
      target_link_options(${PROJECT_NAME} PRIVATE    "/DEF:${CMAKE_CURRENT_SOURCE_DIR}/${PROJECT_NAME}.def")


   else()


      target_link_options(${PROJECT_NAME} PRIVATE "-mwindows")
      target_sources(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/${PROJECT_NAME}.def")


   endif()


    target_link_libraries(${PROJECT_NAME} PRIVATE ${library_references} ${global_library_references})
    add_dependencies(apex_posix draw2d_gdiplus)


elseif (${LINUX} OR ${__BSD__} OR ${__ANDROID__} OR ${__SUNOS__} OR ${__HAIKU__})

   target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_20)
   #set_target_properties(${PROJECT_NAME} PROPERTIES CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)

   if (${FILE_SYSTEM_INOTIFY} AND NOT ${DEBIAN_LIKE} AND ${USE_PKGCONFIG})

      pkg_check_modules(${PROJECT_NAME}_PKGCONFIG libinotify)
      target_compile_options(${PROJECT_NAME} PRIVATE ${${PROJECT_NAME}_PKGCONFIG_CFLAGS})
      target_compile_options(static_${PROJECT_NAME} PRIVATE ${${PROJECT_NAME}_PKGCONFIG_CFLAGS})
      target_link_options(${PROJECT_NAME} PRIVATE ${${PROJECT_NAME}_PKGCONFIG_LDFLAGS})
      target_link_directories(${PROJECT_NAME} PRIVATE ${${PROJECT_NAME}_PKGCONFIG_LIBRARY_DIRS})
      target_link_libraries(${PROJECT_NAME} PRIVATE ${${PROJECT_NAME}_PKGCONFIG_LIBRARIES})
      target_link_libraries(static_${PROJECT_NAME} PRIVATE ${${PROJECT_NAME}_PKGCONFIG_LIBRARIES})
      message(STATUS "${PROJECT_NAME} PKGCONFIG_LDFLAGS is ${${PROJECT_NAME}_PKGCONFIG_LDFLAGS}")

   endif ()
   
   if(CMAKE_SYSTEM_NAME STREQUAL "SunOS")
      list(APPEND library_references
      socket)
	endif()


   target_compile_options(${PROJECT_NAME} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-fpermissive ${EXTRA_CXX_TARGET_COMPILER_OPTIONS}>)
   target_compile_options(static_${PROJECT_NAME} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-fpermissive ${EXTRA_CXX_TARGET_COMPILER_OPTIONS}>)
   target_compile_definitions(static_${PROJECT_NAME} PRIVATE CUBE)

   target_link_libraries(${PROJECT_NAME} PRIVATE ${library_references} ${global_library_references})
   target_link_options(${PROJECT_NAME} PRIVATE -Wl,-z,defs)
   ## target_link_options(static_${PROJECT_NAME} PRIVATE --whole-archive)


endif ()


if(${HAS_KDE})
    add_dependencies(${PROJECT_NAME} acme_windowing_kde5)
elseif(${HAS_GTK4})
    add_dependencies(${PROJECT_NAME} acme_windowing_gtk4)
elseif(${HAS_GTK3})
    add_dependencies(${PROJECT_NAME} acme_windowing_gtk3)
endif()

list(APPEND library_include_directories ${CMAKE_CURRENT_SOURCE_DIR})
list(APPEND library_include_directories ${CMAKE_CURRENT_SOURCE_DIR}/..)
list(APPEND library_include_directories ${CMAKE_CURRENT_SOURCE_DIR}/../..)

target_include_directories(${PROJECT_NAME} PRIVATE ${library_include_directories})
target_include_directories(static_${PROJECT_NAME} PRIVATE ${library_include_directories})


target_compile_definitions(apex_posix PRIVATE _${PROJECT_NAME}_project)



