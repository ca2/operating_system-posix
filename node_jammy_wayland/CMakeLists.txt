cmake_minimum_required(VERSION 3.17)
project(node_jammy_wayland LANGUAGES CXX)

add_library(${PROJECT_NAME} SHARED _factory.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE acme node_linux)
target_link_options(${PROJECT_NAME} PRIVATE -Wl,-z,defs)

add_library(static_${PROJECT_NAME} STATIC _factory.cpp)
target_compile_definitions(static_${PROJECT_NAME} PRIVATE CUBE)
target_link_libraries(static_${PROJECT_NAME} PRIVATE static_acme static_node_linux)
