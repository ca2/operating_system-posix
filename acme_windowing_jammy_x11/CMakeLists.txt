cmake_minimum_required(VERSION 3.17)
project(acme_windowing_jammy_x11 LANGUAGES C CXX)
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
)

if(${__BSD__})
    list(APPEND library_source bsd_x11_session.cpp)
endif()


pkg_check_modules(NATIVE_X11 REQUIRED IMPORTED_TARGET x11 xext xrandr xkbcommon)

add_library(${PROJECT_NAME} SHARED ${library_source})

if(OPENBSD)
    target_include_directories(${PROJECT_NAME} PRIVATE ${NATIVE_X11_INCLUDE_DIRS})
    target_link_directories(${PROJECT_NAME} PRIVATE ${NATIVE_X11_LIBRARY_DIRS})
    target_link_libraries(${PROJECT_NAME} PRIVATE acme ${NATIVE_X11_LIBRARIES} ${global_library_references})
else()
    target_link_libraries(${PROJECT_NAME} PRIVATE acme PkgConfig::NATIVE_X11 ${global_library_references})
endif()
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/.. ${CMAKE_CURRENT_SOURCE_DIR}/../..)
target_compile_definitions(${PROJECT_NAME} PRIVATE _${PROJECT_NAME}_project)
target_link_options(${PROJECT_NAME} PRIVATE -Wl,-z,defs -Wl,-rpath,\$ORIGIN)
