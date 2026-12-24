cmake_minimum_required(VERSION 3.17)
project(accessibility_wayland LANGUAGES CXX)

add_library(accessibility_wayland SHARED _factory.cpp)
target_compile_features(accessibility_wayland PRIVATE cxx_std_20)
target_link_libraries(accessibility_wayland PRIVATE acme accessibility_posix accessibility_atspi)
target_link_options(accessibility_wayland PRIVATE -Wl,-z,defs)
