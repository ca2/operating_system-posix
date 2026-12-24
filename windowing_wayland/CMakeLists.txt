cmake_minimum_required(VERSION 3.17)
project(windowing_wayland LANGUAGES CXX)
add_library(windowing_wayland SHARED native/jammy_backend.cpp native/jammy_factory.cpp
        native/jammy_xkb_text_composition.h)
target_link_libraries(windowing_wayland PRIVATE acme_windowing_wayland windowing_posix aura apex acme)
target_include_directories(windowing_wayland PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/.. ${CMAKE_CURRENT_SOURCE_DIR}/../..)
target_link_options(windowing_wayland PRIVATE -Wl,-z,defs -Wl,-rpath,\$ORIGIN)
