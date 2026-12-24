cmake_minimum_required(VERSION 3.17)
project(node_jammy_x11 LANGUAGES CXX)

find_package(PkgConfig REQUIRED)
pkg_check_modules(JAMMY_NOTIFY_ICON REQUIRED IMPORTED_TARGET gio-2.0 gobject-2.0 glib-2.0 libpng)

add_library(${PROJECT_NAME} SHARED _factory.cpp ../node_jammy_wayland/jammy_notify_icon.cpp ../node_jammy_wayland/jammy_notify_icon.h)
target_link_libraries(${PROJECT_NAME} PRIVATE acme apex aura node_linux PkgConfig::JAMMY_NOTIFY_ICON)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../node_jammy_wayland ${CMAKE_CURRENT_SOURCE_DIR}/.. ${CMAKE_CURRENT_SOURCE_DIR}/../..)
target_link_options(${PROJECT_NAME} PRIVATE -Wl,-z,defs -Wl,-rpath,\$ORIGIN)

add_library(static_${PROJECT_NAME} STATIC _factory.cpp)
target_compile_definitions(static_${PROJECT_NAME} PRIVATE CUBE)
target_link_libraries(static_${PROJECT_NAME} PRIVATE static_acme static_node_linux)
