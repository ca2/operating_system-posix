#include "jammy_xkb_text_composition.h"

#include <cstdlib>
#include <dlfcn.h>
#include <unistd.h>
#include <vector>

bool jammy_xkb_text_composition::load()
{
   if (m_load_attempted)
      return m_pstate != nullptr;
   m_load_attempted = true;

   m_plibrary = dlopen(
      "libxkbcommon.so.0",
      RTLD_NOW | RTLD_LOCAL);

   if (!m_plibrary)
      return false;

#define XKB_RESOLVE(name)                                      \
   m_pfn_##name = reinterpret_cast<decltype(&xkb_##name)>( \
      dlsym(m_plibrary, "xkb_" #name));                     \
   if (!m_pfn_##name) { unload(); return false; }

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

   return initialize_compose_state();
}

bool jammy_xkb_text_composition::initialize_compose_state()
{
   m_pcontext = m_pfn_context_new(
      XKB_CONTEXT_NO_FLAGS);

   if (!m_pcontext)
      return false;

   const char* pszLocale = std::getenv("LC_ALL");

   if (!pszLocale || !*pszLocale)
      pszLocale = std::getenv("LC_CTYPE");

   if (!pszLocale || !*pszLocale)
      pszLocale = std::getenv("LANG");

   if (!pszLocale || !*pszLocale)
      pszLocale = "en_US.UTF-8";

#ifdef __FreeBSD__
   if (!std::getenv("XLOCALEDIR") && access("/usr/local/lib/X11/locale/compose.dir", R_OK) == 0)
   {
      setenv("XLOCALEDIR", "/usr/local/lib/X11/locale", 0);
   }
#endif

   m_ptable = m_pfn_compose_table_new_from_locale(
      m_pcontext,
      pszLocale,
      XKB_COMPOSE_COMPILE_NO_FLAGS);

   if (!m_ptable)
   {
      m_ptable = m_pfn_compose_table_new_from_locale(
         m_pcontext,
         "en_US.UTF-8",
         XKB_COMPOSE_COMPILE_NO_FLAGS);
   }

   if (!m_ptable)
      return false;

   m_pstate = m_pfn_compose_state_new(
      m_ptable,
      XKB_COMPOSE_STATE_NO_FLAGS);

   return m_pstate != nullptr;
}

bool jammy_xkb_text_composition::process(
   xkb_keysym_t keysym,
   const std::string& fallbackText,
   std::string& committedText)
{
   committedText.clear();

   if (!load())
   {
      committedText = fallbackText;
      return !committedText.empty();
   }

   auto result = m_pfn_compose_state_feed(m_pstate, keysym);

   if (result == XKB_COMPOSE_FEED_IGNORED)
      return false;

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

bool jammy_xkb_text_composition::cancel_pending()
{
   if (!m_pstate || m_pfn_compose_state_get_status(m_pstate) != XKB_COMPOSE_COMPOSING)
      return false;
   reset();
   return true;
}

void jammy_xkb_text_composition::reset()
{
   if (m_pstate)
      m_pfn_compose_state_reset(m_pstate);
}

void jammy_xkb_text_composition::unload()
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

jammy_xkb_text_composition::~jammy_xkb_text_composition()
{
   unload();
}
