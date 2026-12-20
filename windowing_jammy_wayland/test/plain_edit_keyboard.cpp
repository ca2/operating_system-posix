#include "../platform.h"
#include "../copydesk.h"
#include "../window.h"
#include "acme/platform/application.h"
#include "acme/platform/node.h"
#include "acme/platform/session.h"
#include "acme/platform/system.h"
#include "acme/filesystem/file/memory_file.h"
#include "aura/user/user/plain_text_tree.h"
#include "aura/user/user/plain_edit.h"
#include "aura/message/user.h"
#include "aura/windowing/windowing.h"

#include <cstdio>
#include <cstdlib>
#include <linux/input-event-codes.h>
#include <xkbcommon/xkbcommon-keysyms.h>

namespace
{
   class recording_copydesk : public windowing_jammy_wayland::copydesk
   {
   public:
      bool _get_plain_text(::string & text) override
      {
         text = "clipboard text";
         return true;
      }
   };

   class test_system : public ::platform::system
   {
   public:
      ::windowing::windowing test_windowing;

      ::windowing::windowing * windowing() override { return &test_windowing; }
   };

   class recording_edit : public ::user::plain_edit
   {
   public:
      ::string committed_text;
      int backspaces = 0;
      int selection_changes = 0;

      bool is_window_enabled() override { return true; }
      void queue_graphics_call(const ::function<void(::draw2d::graphics_pointer &)> &) override {}
      void set_need_redraw(const ::i32_rectangle_array_base &, ::draw2d::graphics *, ::function<void()>, bool) override {}
      void post_redraw(bool) override {}
      ::timer * set_timer(const ::e_timer &, const class ::time &, const ::timer_callback &, ::timer_handler *) override
      {
         return nullptr;
      }
      void kill_timer(const ::e_timer &) override {}
      character_count get_text_length() override { return committed_text.length(); }
      void set_text_selection(character_count, character_count, const ::action_context &) override
      {
         ++selection_changes;
      }
      void _001DeleteSel(bool backspace, const ::action_context &) override
      {
         if (backspace) ++backspaces;
      }
      void insert_text(const ::scoped_string & text, bool, const ::action_context &) override
      {
         committed_text += text;
      }
   };

   class recording_window : public windowing_jammy_wayland::window
   {
   public:
      recording_edit * edit = nullptr;
      ::user::e_key last_key = ::user::e_key_none;

      void message_handler(::message::message * message) override
      {
         if (message->m_eusermessage == ::user::e_message_key_down)
            last_key = message->m_union.m_pkey->m_ekey;
         edit->route_message(message);
      }
   };
}

int main()
{
   setenv("LC_ALL", "en_US.UTF-8", 1);
   test_system runtime;
   runtime.m_pnode = ::pointer<::platform::node>(allocate_t{});
   ::pointer<::platform::application> app(allocate_t{});
   app->m_papplication = app;
   ::pointer<::platform::session> session(allocate_t{});
   app->m_psession = session;
   ::pointer<recording_edit> edit(allocate_t{});
   edit->m_papplication = app;
   edit->defer_create_synchronization();
   edit->install_message_routing(edit);
   ::pointer<recording_window> window(allocate_t{});
   window->m_papplication = app;
   window->m_visible = true;
   window->edit = edit;

   window->native_key(KEY_A, XKB_KEY_a, true, "a", true);
   window->native_key(KEY_A, XKB_KEY_a, false, "a", false);
   if (edit->committed_text != "a") return 1;

   window->native_key(KEY_BACKSPACE, XKB_KEY_BackSpace, true, "\b", false);
   window->native_key(KEY_BACKSPACE, XKB_KEY_BackSpace, false, "\b", false);
   window->native_key(KEY_BACKSPACE, XKB_KEY_NoSymbol, true, "", false);
   if (edit->backspaces != 2 || edit->committed_text != "a") return 2;

   window->native_key(KEY_APOSTROPHE, XKB_KEY_dead_acute, true, "", true);
   window->native_key(KEY_E, XKB_KEY_e, true, "e", true);
   if (edit->committed_text != "a\xc3\xa9") return 3;

   window->native_key(KEY_APOSTROPHE, XKB_KEY_dead_acute, true, "", true);
   window->native_key(KEY_BACKSPACE, XKB_KEY_BackSpace, true, "\b", false);
   window->native_key(KEY_E, XKB_KEY_e, true, "e", true);
   if (edit->backspaces != 2 || edit->committed_text != "a\xc3\xa9" "e") return 4;

   window->native_key(KEY_E, XKB_KEY_e, true, "\005", false);
   if (edit->committed_text != "a\xc3\xa9" "e") return 5;
   edit->m_bMultiLine = false;
   window->set_keyboard_focus(edit);
   if (edit->selection_changes != 1) return 6;
   window->native_focus(true);
   window->native_focus(false);
   window->native_focus(true);
   if (edit->selection_changes != 1 || !edit->m_bCaretVisible) return 7;
   window->native_key(KEY_HOME, XKB_KEY_Home, true, "", false);
   if (window->last_key != ::user::e_key_home) return 8;
   window->native_key(KEY_END, XKB_KEY_End, true, "", false);
   if (window->last_key != ::user::e_key_end) return 9;
   window->native_key(KEY_KP7, XKB_KEY_KP_Home, true, "", false);
   if (window->last_key != ::user::e_key_home) return 10;
   window->native_key(KEY_KP1, XKB_KEY_KP_End, true, "", false);
   if (window->last_key != ::user::e_key_end) return 11;
   recording_copydesk clipboard;
   ::user::copydesk & editor_clipboard = clipboard;
   ::string pasted_text;
   if (!editor_clipboard.get_plain_text(pasted_text) || pasted_text != "clipboard text") return 12;
   edit->m_base64map["%pack1%"] = "AAECAwQFBgc=";
   edit->m_base64map["%pack2%"] = "BAUG";
   const ::string packed = "Before image:data:image/png;base64,%pack1%, after image:data:image/png;base64;%pack2% end";
   const auto first = packed.find_index("image:");
   const auto boundary = packed.find_index("%pack1%") + 7;
   const auto second = packed.find_index("image:", boundary);
   const auto secondBoundary = packed.find_index("%pack2%") + 7;
   auto start = boundary - 1;
   auto end = boundary;
   edit->expand_data_pack_range(packed, start, end);
   if (start != first || end != boundary) return 13;
   start = first;
   end = first + 1;
   edit->expand_data_pack_range(packed, start, end);
   if (start != first || end != boundary) return 14;
   start = boundary;
   end = boundary + 1;
   edit->expand_data_pack_range(packed, start, end);
   if (start != boundary || end != boundary + 1) return 15;
   start = first + 12;
   end = second + 2;
   edit->expand_data_pack_range(packed, start, end);
   if (start != first || end != secondBoundary) return 16;
   const auto delete_at = [&](character_count caret, bool backspace)
   {
      auto tree = edit->create_newø<::user::plain_text_tree>();
      ::pointer<::memory_file> file(allocate_t{}, packed.data(), packed.size());
      tree->SetFile(file);
      edit->set_root(tree, true);
      tree->m_iSelBeg = caret;
      tree->m_iSelEnd = caret;
      edit->m_iaLineLength.erase_all();
      edit->m_iaLineLength.add(packed.size());

      ::draw2d::graphics_pointer graphics;
      ::collection::index line = -1;
      character_count deletionStart;
      character_count deletionEnd;
      if (!edit->_plain_edit_on_delete(graphics, line, deletionStart, deletionEnd, backspace)) return false;
      ::string expanded;
      ::string raw;
      edit->get_text(expanded, 0, -1, nullptr, nullptr, &raw);
      return raw == packed.left(first) + packed.substr(boundary)
         && tree->m_iSelBeg == first && tree->m_iSelEnd == first;
   };
   if (!delete_at(boundary, true) || !delete_at(first, false)) return 17;
   start = end = first + 4;
   if (!edit->expand_data_pack_range(packed, start, end) || start != first || end != boundary) return 18;
   start = end = boundary;
   if (edit->expand_data_pack_range(packed, start, end)) return 19;
   const ::string plainPack = "before data:text/plain;base64,%pack1% after";
   start = end = plainPack.find_index("%pack1%");
   if (!edit->expand_data_pack_range(plainPack, start, end)
      || start != plainPack.find_index("data:") || end != plainPack.find_index(" after")) return 20;
   std::puts("Pack deletion preserved both boundaries and adjacent text.");
   std::puts("The editor's public clipboard read reached the Wayland text handler.");
   std::puts("Synthetic Wayland keys reached plain_edit: Home, End, text, Compose, Backspace, shortcut filtering, and focus restoration.");
}
