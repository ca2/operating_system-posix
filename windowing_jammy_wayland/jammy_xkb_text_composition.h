//
// Created by camilo on 2026-12-19 14:04 <3ThomasBorregaardSørensen!! Mummi!! bilbo!!
//

#pragma once

#include <string>

#include <xkbcommon/xkbcommon.h>
#include <xkbcommon/xkbcommon-compose.h>


class jammy_xkb_text_composition
{
private:

   using context_new_t =
      decltype(&xkb_context_new);

   using context_unref_t =
      decltype(&xkb_context_unref);

   using compose_table_new_from_locale_t =
      decltype(&xkb_compose_table_new_from_locale);

   using compose_table_unref_t =
      decltype(&xkb_compose_table_unref);

   using compose_state_new_t =
      decltype(&xkb_compose_state_new);

   using compose_state_unref_t =
      decltype(&xkb_compose_state_unref);

   using compose_state_feed_t =
      decltype(&xkb_compose_state_feed);

   using compose_state_get_status_t =
      decltype(&xkb_compose_state_get_status);

   using compose_state_get_utf8_t =
      decltype(&xkb_compose_state_get_utf8);

   using compose_state_reset_t =
      decltype(&xkb_compose_state_reset);


   void* m_plibrary = nullptr;
   bool m_load_attempted = false;

   xkb_context* m_pcontext = nullptr;
   xkb_compose_table* m_ptable = nullptr;
   xkb_compose_state* m_pstate = nullptr;

   context_new_t m_pfn_context_new = nullptr;
   context_unref_t m_pfn_context_unref = nullptr;

   compose_table_new_from_locale_t m_pfn_compose_table_new_from_locale = nullptr;
   compose_table_unref_t m_pfn_compose_table_unref = nullptr;

   compose_state_new_t m_pfn_compose_state_new = nullptr;
   compose_state_unref_t m_pfn_compose_state_unref = nullptr;

   compose_state_feed_t m_pfn_compose_state_feed = nullptr;
   compose_state_get_status_t m_pfn_compose_state_get_status = nullptr;
   compose_state_get_utf8_t m_pfn_compose_state_get_utf8 = nullptr;
   compose_state_reset_t m_pfn_compose_state_reset = nullptr;


   bool initialize_compose_state();
   void unload();

public:
   jammy_xkb_text_composition() = default;
   ~jammy_xkb_text_composition();
   jammy_xkb_text_composition(const jammy_xkb_text_composition &) = delete;
   jammy_xkb_text_composition & operator=(const jammy_xkb_text_composition &) = delete;

   bool load();
   bool process(xkb_keysym_t keysym, const std::string & fallbackText, std::string & committedText);
   bool cancel_pending();
   void reset();
};
