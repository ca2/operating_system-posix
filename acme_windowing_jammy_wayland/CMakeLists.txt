cmake_minimum_required(VERSION 3.17)
project(acme_windowing_jammy_wayland LANGUAGES C CXX)
find_package(PkgConfig REQUIRED)




list(APPEND library_source
        _.cpp
        _.h
        _factory.cpp
        clipboard.cpp
        clipboard.h
        display.cpp
        display.h
        platform.cpp
        platform.h
        runtime_impl.cpp
        runtime_impl.h
        runtime.cpp
        runtime.h
        window.cpp
        window.h
        window_base.cpp
        window_base.h
        window_base_impl.cpp
        window_base_impl.h
        windowing.cpp
        windowing.h
        ../wayland_static/wayland-xdg_wm_base.c
)




pkg_check_modules(NATIVE_WAYLAND REQUIRED IMPORTED_TARGET wayland-client wayland-cursor xkbcommon)
#set(native_sources jammy_runtime.cpp jammy_backend.cpp jammy_factory.cpp ../wayland_static/wayland-xdg_wm_base.c
#        display.h)

add_library(${PROJECT_NAME} SHARED ${library_source})


target_link_libraries(${PROJECT_NAME} PRIVATE acme PkgConfig::NATIVE_WAYLAND)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/.. ${CMAKE_CURRENT_SOURCE_DIR}/../..)
target_compile_definitions(${PROJECT_NAME} PRIVATE _${PROJECT_NAME}_project)
target_link_options(${PROJECT_NAME} PRIVATE -Wl,-z,defs -Wl,-rpath,\$ORIGIN)

option(CA2_NATIVE_WAYLAND_TESTS "Build Wayland protocol and live smoke tests" OFF)
if(CA2_NATIVE_WAYLAND_TESTS)
   add_executable(native_wayland_runtime_test test/runtime_smoke.cpp)
   target_link_libraries(native_wayland_runtime_test PRIVATE ${PROJECT_NAME} acme)
   # Callback-level regression test: implementation is included by the test so
   # real seat/XKB events can be exercised without injecting desktop keystrokes.
   add_executable(native_wayland_keyboard_test test/keyboard_events.cpp ../wayland_static/wayland-xdg_wm_base.c)
   target_link_libraries(native_wayland_keyboard_test PRIVATE ${PROJECT_NAME} acme PkgConfig::NATIVE_WAYLAND)
endif()
