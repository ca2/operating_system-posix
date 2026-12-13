cmake_minimum_required(VERSION 3.17)
project(acme_windowing_gtk3 CXX)




message(STATUS "PROJECT_NAME is ${PROJECT_NAME}")
message(STATUS "CMAKE_SYSTEM_NAME is ${CMAKE_SYSTEM_NAME}")



if(${WIN32})
   set(LIBCXX_TARGETING_MSVC ON)
else ()
   set(LIBCXX_TARGETING_MSVC OFF)
endif ()



list(APPEND library_source
        _.cpp
        _.h
        _factory.cpp
        display.cpp
        display.h
        platform.cpp
        platform.h
        gdk_gdk.cpp
        gdk_gdk.h
        keyboard.cpp
        keyboard.h
        #xkb_input.cpp
        #xkb_input.h
        window.cpp
        window.h
        windowing.cpp
        windowing.h
        )


list(APPEND library_references
   acme
   gnome_library
  acme_windowing_g
)




add_library(${PROJECT_NAME} SHARED ${library_source}
   gtk3.cpp)
target_precompile_headers(${PROJECT_NAME} PRIVATE platform.h)

if(CMAKE_SYSTEM_NAME STREQUAL "NetBSD" AND CA2_BUILD_PACKAGE_UI)
   set(static_library_source ${library_source})
   # The common GDK helpers are already part of static_acme_windowing_g.
   list(REMOVE_ITEM static_library_source gdk_gdk.cpp)
   add_library(static_${PROJECT_NAME} STATIC ${static_library_source} gtk3.cpp)
   target_compile_definitions(static_${PROJECT_NAME} PRIVATE CUBE HAS_GTK3 UNICODE _UNICODE)
   if(NOT NO_PRECOMPILED_HEADER)
      target_precompile_headers(static_${PROJECT_NAME} PRIVATE platform.h)
   endif()
endif()

if(CMAKE_SYSTEM_NAME MATCHES "^(FreeBSD|OpenBSD|NetBSD)$")
   target_sources(${PROJECT_NAME} PRIVATE ../acme_windowing_g/bsd_x11_session.cpp)
   if(TARGET static_${PROJECT_NAME})
      target_sources(static_${PROJECT_NAME} PRIVATE ../acme_windowing_g/bsd_x11_session.cpp)
   endif()
   set_source_files_properties(../acme_windowing_g/bsd_x11_session.cpp PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES LINKER_LANGUAGE CXX)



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



   target_link_libraries(${PROJECT_NAME} PRIVATE acme apex aqua aura Gdiplus)
elseif (${LINUX} OR ${__BSD__} OR ${__ANDROID__} OR ${__SUNOS__} OR ${__HAIKU__})


   pkg_check_modules(${PROJECT_NAME}_PKGCONFIG glib-2.0 gtk+-3.0 gdk-3.0 ${APPINDICATOR_PKG_MODULE})

   target_compile_options(${PROJECT_NAME} PRIVATE ${${PROJECT_NAME}_PKGCONFIG_CFLAGS})
   #target_compile_options(${PROJECT_NAME} PRIVATE -std=c++14)
   #target_link_options(${PROJECT_NAME} PRIVATE ${GTK_LDFLAGS})
   target_link_libraries(${PROJECT_NAME} PRIVATE ${library_references} ${global_library_references} ${${PROJECT_NAME}_PKGCONFIG_LIBRARIES})
   target_link_options(${PROJECT_NAME} PRIVATE -Wl,-z,defs)
   message("PKGCONFIG_LIBRARIES is " ${${PROJECT_NAME}_PKGCONFIG_LIBRARIES})
endif ()

add_dependencies(${PROJECT_NAME} acme acme_windowing_g)

target_link_directories(${PROJECT_NAME} PRIVATE ${LIBRARY_OUTPUT_PATH})
target_link_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../../../operating_system/storage-${OPERATING_SYSTEM_NAME}/library/x64/basis)
target_link_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../../../operating_system/storage-${OPERATING_SYSTEM_NAME}/third/library/x64/basis)


target_include_directories(${PROJECT_NAME} PRIVATE $ENV{HOME}/__config)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../..)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../../../source)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../../../source/app)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../../../source/app/_include)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../../../source/include)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../../../operating_system/operating_system-${OPERATING_SYSTEM_NAME})
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../../../operating_system/operating_system-${OPERATING_SYSTEM_NAME}/_include)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})


target_compile_definitions(${PROJECT_NAME} PRIVATE _${PROJECT_NAME}_project)
target_compile_definitions(${PROJECT_NAME} PRIVATE UNICODE)
target_compile_definitions(${PROJECT_NAME} PRIVATE _UNICODE)

if(TARGET static_${PROJECT_NAME})
    pkg_check_modules(NETBSD_ACME_GTK3 REQUIRED IMPORTED_TARGET gtk+-3.0 x11 ${APPINDICATOR_PKG_MODULE})
    target_include_directories(static_${PROJECT_NAME} PRIVATE "$<TARGET_PROPERTY:${PROJECT_NAME},INCLUDE_DIRECTORIES>")
    target_link_libraries(static_${PROJECT_NAME} PRIVATE
        static_acme static_gnome_library static_acme_windowing_g PkgConfig::NETBSD_ACME_GTK3)
endif()

if(BUILD_TESTING)
   add_executable(gtk3_show_after_create_test test/show_after_create.cpp)
   target_compile_features(gtk3_show_after_create_test PRIVATE cxx_std_20)
   get_target_property(gtk3_show_test_includes ${PROJECT_NAME} INCLUDE_DIRECTORIES)
   target_include_directories(gtk3_show_after_create_test PRIVATE ${gtk3_show_test_includes})
   target_compile_options(gtk3_show_after_create_test PRIVATE ${${PROJECT_NAME}_PKGCONFIG_CFLAGS})
   target_link_libraries(gtk3_show_after_create_test PRIVATE ${PROJECT_NAME} ${library_references} ${global_library_references} ${${PROJECT_NAME}_PKGCONFIG_LIBRARIES})
   add_test(NAME gtk3_show_after_create_test COMMAND gtk3_show_after_create_test)
endif()
