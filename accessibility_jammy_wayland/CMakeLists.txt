cmake_minimum_required(VERSION 3.17)
project(accessibility_jammy_wayland LANGUAGES CXX)

add_library(${PROJECT_NAME} SHARED _factory.cpp)
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_20)
target_link_libraries(${PROJECT_NAME} PRIVATE acme accessibility_posix accessibility_atspi)
target_link_options(${PROJECT_NAME} PRIVATE -Wl,-z,defs)
