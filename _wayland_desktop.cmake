

message("_wayland_desktop.cmake begin ------------")


if(NOT ${WAYLAND_DESKTOP})
message(ERROR error)
endif()

add_compile_definitions(__WAYLAND_DESKTOP__)


message("_wayland_desktop.cmake end ------------")



