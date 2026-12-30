cmake_minimum_required(VERSION 3.17)
project(windowing_jammy_x11 LANGUAGES CXX)


find_package(PkgConfig REQUIRED)
pkg_check_modules(JAMMY_NOTIFY_ICON REQUIRED IMPORTED_TARGET gio-2.0 gobject-2.0 glib-2.0 libpng)

list(APPEND library_source
        _.cpp
        _.h
        _factory.cpp
        copydesk.cpp
        copydesk.h
        display.cpp
        display.h
        graphics.cpp
        graphics.h
        monitor.h
        ../windowing_jammy_wayland/jammy_xkb_text_composition.cpp
        ../windowing_jammy_wayland/jammy_xkb_text_composition.h
        ../windowing_jammy_wayland/jammy_desktop_integration.cpp
        ../windowing_jammy_wayland/jammy_desktop_integration.h
        ../node_jammy_wayland/jammy_notify_icon.cpp
        ../node_jammy_wayland/jammy_notify_icon.h
        platform.cpp
        platform.h
        window.cpp
        window.h
        windowing.cpp
        windowing.h
)


add_library(${PROJECT_NAME} SHARED ${library_source})

target_link_libraries(${PROJECT_NAME} PRIVATE acme_windowing_jammy_x11 windowing_posix aura apex acme PkgConfig::JAMMY_NOTIFY_ICON ${CMAKE_DL_LIBS} ${global_library_references})
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/.. ${CMAKE_CURRENT_SOURCE_DIR}/../..)
target_compile_definitions(${PROJECT_NAME} PRIVATE _${PROJECT_NAME}_project)
target_link_options(${PROJECT_NAME} PRIVATE -Wl,-z,defs -Wl,-rpath,\$ORIGIN)
