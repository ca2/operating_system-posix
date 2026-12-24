

//
// Created by camilo on 2026-12-19 16319 <3ThomasBorregaardSørensen!! Mummi!! bilbo!!
//
//
// Created by camilo on 12/19/26.
//
#include "platform.h"
#include "window_base_impl.h"
#include <sys/mman.h>


namespace acme_windowing_jammy_wayland
{
    shm_buffer::shm_buffer()
    {
        m_pData = MAP_FAILED;


    }
    shm_buffer::~shm_buffer()
    {

        if (m_pwlbuffer)
        {
            wl_buffer_destroy(m_pwlbuffer);
        }

        if (m_pData != MAP_FAILED)
        {
            munmap(m_pData, bytes);

        }

    }
}//  namespace acme_windowing_jammy_wayland




