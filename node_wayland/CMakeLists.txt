cmake_minimum_required(VERSION 3.17)
project(node_wayland LANGUAGES CXX)

add_library(node_wayland SHARED _factory.cpp)
target_link_libraries(node_wayland PRIVATE acme node_linux)
target_link_options(node_wayland PRIVATE -Wl,-z,defs)

add_library(static_node_wayland STATIC _factory.cpp)
target_compile_definitions(static_node_wayland PRIVATE CUBE)
target_link_libraries(static_node_wayland PRIVATE static_acme static_node_linux)
