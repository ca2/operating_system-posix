//
// Created by camilo on 2026-12-19 15:38 <3ThomasBorregaardSørensen!! Mummi!! bilbo!!
//
//
// Created by camilo on 2024-05-26 22:03 <3ThomasBorregaardSorensen!!
//
#include "platform.h"
#include "windowing.h"
#include "acme/nano/nano.h"
#include "acme/user/micro/user.h"
#include "acme/parallelization/manual_reset_happening.h"
#include "acme/platform/node.h"
#include "acme/platform/system.h"
//#include <X11/Xatom.h>
//#include <xkbcommon/xkbcommon.h>
//#include <X11/XKBlib.h>
//#include <X11/Xutil.h>
#include "acme/windowing/display.h"
#include <thread>



namespace acme_windowing_jammy_wayland
{

    void windowing::initialize_windowing() {}
    ::windowing::enum_windowing windowing::calculate_ewindowing() { return ::windowing::e_windowing_wayland; }
    void windowing::main_send(const ::procedure & p) { acme_display()->display_send(p); }
    void windowing::main_post(const ::procedure & p) { acme_display()->display_post(p); }
    void windowing::user_send(const ::procedure & p) { main_send(p); }
    void windowing::user_post(const ::procedure & p) { main_post(p); }
    void windowing::windowing_application_on_system_start() { system()->on_branch_system_from_main_thread_startup(this); }
    void windowing::run()
    {
        while (::task_get_run())
        {
            auto task = ::get_task();
            if (task) task->task_iteration();
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
    }

} // namespace acme_windowing_jammy_wayland



