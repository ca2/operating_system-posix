//
// Created by camilo on 2026-12-19 14:04 <3ThomasBorregaardSørensen!! Mummi!! bilbo!!
//

#pragma once

#include <dlfcn.h>

#include <xkbcommon/xkbcommon.h>
#include <xkbcommon/xkbcommon-compose.h>


class jammy_xkb_text_composition :
    virtual public ::particle
{
public:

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


   bool load()
   {
      if (m_plibrary)
         return true;

      m_plibrary = dlopen(
         "libxkbcommon.so.0",
         RTLD_NOW | RTLD_LOCAL);

      if (!m_plibrary)
         return false;

#define XKB_RESOLVE(name)                                      \
      m_pfn_##name = reinterpret_cast<decltype(&xkb_##name)>( \
         dlsym(m_plibrary, "xkb_" #name));                     \
      if (!m_pfn_##name) return false;

      XKB_RESOLVE(context_new)
      XKB_RESOLVE(context_unref)

      XKB_RESOLVE(compose_table_new_from_locale)
      XKB_RESOLVE(compose_table_unref)

      XKB_RESOLVE(compose_state_new)
      XKB_RESOLVE(compose_state_unref)

      XKB_RESOLVE(compose_state_feed)
      XKB_RESOLVE(compose_state_get_status)
      XKB_RESOLVE(compose_state_get_utf8)
      XKB_RESOLVE(compose_state_reset)

#undef XKB_RESOLVE

      return initialize();
   }


   bool initialize()
   {
      m_pcontext = m_pfn_context_new(
         XKB_CONTEXT_NO_FLAGS);

      if (!m_pcontext)
         return false;

      const char* pszLocale = std::getenv("LC_CTYPE");

      if (!pszLocale || !*pszLocale)
         pszLocale = std::getenv("LC_ALL");

      if (!pszLocale || !*pszLocale)
         pszLocale = std::getenv("LANG");

      if (!pszLocale || !*pszLocale)
         pszLocale = "C";

      m_ptable = m_pfn_compose_table_new_from_locale(
         m_pcontext,
         pszLocale,
         XKB_COMPOSE_COMPILE_NO_FLAGS);

      if (!m_ptable)
         return false;

      m_pstate = m_pfn_compose_state_new(
         m_ptable,
         XKB_COMPOSE_STATE_NO_FLAGS);

      return m_pstate != nullptr;
   }


   // Returns:
   // true  = composition has been committed
   // false = no committed text yet

   bool process(
      xkb_keysym_t keysym,
      const std::string& fallbackText,
      std::string& committedText)
   {
      committedText.clear();

      if (!m_pstate)
      {
         committedText = fallbackText;
         return !committedText.empty();
      }

      auto result = m_pfn_compose_state_feed(m_pstate, keysym);

      if (result == XKB_COMPOSE_FEED_IGNORED)
      {
         committedText = fallbackText;
         return !committedText.empty();
      }

      switch (m_pfn_compose_state_get_status(m_pstate))
      {
      case XKB_COMPOSE_COMPOSING:
         // A dead key or incomplete compose sequence.
         // Wait for another key.
         return false;

      case XKB_COMPOSE_COMPOSED:
      {
         std::vector<char> buffer(256);

         int length = m_pfn_compose_state_get_utf8(
            m_pstate,
            buffer.data(),
            buffer.size());

         if (length > 0)
         {
            if ((size_t)length >= buffer.size())
            {
               buffer.resize((size_t)length + 1);

               length = m_pfn_compose_state_get_utf8(
                  m_pstate,
                  buffer.data(),
                  buffer.size());
            }

            if (length > 0)
               committedText.assign(
                  buffer.data(),
                  (size_t)length);
         }

         m_pfn_compose_state_reset(m_pstate);

         return !committedText.empty();
      }

      case XKB_COMPOSE_CANCELLED:
         m_pfn_compose_state_reset(m_pstate);

         // Let the current key's normal text pass through.
         committedText = fallbackText;
         return !committedText.empty();

      case XKB_COMPOSE_NOTHING:
      default:
         committedText = fallbackText;
         return !committedText.empty();
      }
   }


   void reset()
   {
      if (m_pstate)
         m_pfn_compose_state_reset(m_pstate);
   }


   void unload()
   {
      if (m_pstate)
      {
         m_pfn_compose_state_unref(m_pstate);
         m_pstate = nullptr;
      }

      if (m_ptable)
      {
         m_pfn_compose_table_unref(m_ptable);
         m_ptable = nullptr;
      }

      if (m_pcontext)
      {
         m_pfn_context_unref(m_pcontext);
         m_pcontext = nullptr;
      }

      if (m_plibrary)
      {
         dlclose(m_plibrary);
         m_plibrary = nullptr;
      }
   }


   ~jammy_xkb_text_composition()
   {
      unload();
   }

};