//
// Created by camilo on 2026-12-19 16:12 <3ThomasBorregaardSørensen!! Mummi!! bilbo!!
//
//
// Created by camilo on 12/19/26.
//
#pragma once


#include "acme_windowing_jammy_wayland/runtime.h"
#include "acme_windowing_jammy_wayland/clipboard.h"
#include "acme_windowing_jammy_wayland/window_base_impl.h"


#include <xkbcommon/xkbcommon.h>
#include <deque>
#include <thread>
#include <atomic>
#include <cerrno>
#include <future>
#include <mutex>



namespace acme_windowing_jammy_wayland
{



    struct output_state : virtual public ::particle
    {

        runtime::impl * owner; wl_output * handle; output value;



    };





    struct runtime::impl :
        virtual public particle
    {
        runtime * owner;
        wl_display * display = nullptr;
        wl_registry * registry = nullptr;
        wl_compositor * compositor = nullptr;
        wl_shm * shm = nullptr;
        xdg_wm_base * shell = nullptr;
        wl_seat * seat = nullptr;
        clipboard clipboard_selection;
        wl_pointer * pointer = nullptr;
        wl_keyboard * keyboard = nullptr;
        wl_cursor_theme * cursor_theme = nullptr;
        wl_surface * cursor_surface = nullptr;
        wl_cursor * applied_cursor = nullptr;
        uint32_t pointer_enter_serial = 0;

        void set_pointer_cursor(const char * name);
        xkb_context * xkb = nullptr;
        xkb_keymap * keymap = nullptr;
        xkb_state * keyboard_state = nullptr;
        window_base::impl * pointer_window = nullptr;
        window_base::impl * keyboard_window = nullptr;
        ::map<uint32_t, uint32_t> pressed_keys;
        double pointer_x = 0, pointer_y = 0;
        uint32_t serial = 0;
        uint32_t button_press_serial = 0;
        ::map<uint32_t, ::pointer<output_state>> outputs;
        std::thread thread;
        std::atomic<bool> running{true};
        int wake = -1;
        std::mutex mutex;
        std::deque<std::function<void()>> jobs;
        ::map<wl_surface *, window_base::impl *> windows;


        ~impl();

        void drain();

        void loop();

    };

} // namespace acme_windowing_jammy_wayland
