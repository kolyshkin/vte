/*
 * Copyright © 2026 Kir Kolyshkin
 *
 * This library is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published
 * by the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this library.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <config.h>

#include <string>
#include <string_view>

#include <glib.h>
#include <gtk/gtk.h>

#include "keymap.h"

using namespace std::literals;

constexpr auto S = guint{GDK_SHIFT_MASK};
constexpr auto C = guint{GDK_CONTROL_MASK};
constexpr auto A = guint{VTE_ALT_MASK};

/* What the key sends without modifyOtherKeys; only used for BackSpace */
constexpr auto X = "x"sv;

struct ModifyOtherKeysTest {
        guint keyval;
        guint modifiers;
        std::string_view normal;
        std::string_view level1; /* empty if the key is sent unchanged */
        std::string_view level2; /* empty if the key is sent unchanged */
};

/* The expected results are what xterm 411 sends with metaSendsEscape
 * enabled, except where noted.
 */
constexpr ModifyOtherKeysTest modify_other_keys_tests[] = {
        {GDK_KEY_a,             0,      X,      "",                ""},
        {GDK_KEY_A,             S,      X,      "",                "\e[27;2;65~"},
        {GDK_KEY_a,             C,      X,      "",                "\e[27;5;97~"},
        {GDK_KEY_a,             A,      X,      "",                "\e[27;3;97~"},
        {GDK_KEY_A,             S|C,    X,      "",                "\e[27;6;65~"},
        {GDK_KEY_A,             S|A,    X,      "",                "\e[27;4;65~"},
        {GDK_KEY_a,             C|A,    X,      "",                "\e[27;7;97~"},
        {GDK_KEY_A,             S|C|A,  X,      "",                "\e[27;8;65~"},
        {GDK_KEY_1,             0,      X,      "",                ""},
        {GDK_KEY_exclam,        S,      X,      "",                ""},
        {GDK_KEY_1,             C,      X,      "\e[27;5;49~",     "\e[27;5;49~"},
        {GDK_KEY_1,             A,      X,      "",                "\e[27;3;49~"},
        {GDK_KEY_exclam,        S|C,    X,      "\e[27;6;33~",     "\e[27;6;33~"},
        {GDK_KEY_exclam,        S|A,    X,      "",                "\e[27;4;33~"},
        {GDK_KEY_1,             C|A,    X,      "\e[27;7;49~",     "\e[27;7;49~"}, /* xterm 1: CSI 27;5;49~ */
        {GDK_KEY_exclam,        S|C|A,  X,      "\e[27;8;33~",     "\e[27;8;33~"}, /* xterm 1: CSI 27;6;33~ */
        {GDK_KEY_2,             0,      X,      "",                ""},
        {GDK_KEY_at,            S,      X,      "",                "\e[27;2;64~"},
        {GDK_KEY_2,             C,      X,      "",                "\e[27;5;50~"},
        {GDK_KEY_2,             A,      X,      "",                "\e[27;3;50~"},
        {GDK_KEY_at,            S|C,    X,      "",                "\e[27;6;64~"},
        {GDK_KEY_at,            S|A,    X,      "",                "\e[27;4;64~"},
        {GDK_KEY_2,             C|A,    X,      "",                "\e[27;7;50~"},
        {GDK_KEY_at,            S|C|A,  X,      "",                "\e[27;8;64~"},
        {GDK_KEY_6,             0,      X,      "",                ""},
        {GDK_KEY_asciicircum,   S,      X,      "",                "\e[27;2;94~"},
        {GDK_KEY_6,             C,      X,      "",                "\e[27;5;54~"},
        {GDK_KEY_6,             A,      X,      "",                "\e[27;3;54~"},
        {GDK_KEY_asciicircum,   S|C,    X,      "",                "\e[27;6;94~"},
        {GDK_KEY_asciicircum,   S|A,    X,      "",                "\e[27;4;94~"},
        {GDK_KEY_6,             C|A,    X,      "",                "\e[27;7;54~"},
        {GDK_KEY_asciicircum,   S|C|A,  X,      "",                "\e[27;8;94~"},
        {GDK_KEY_grave,         0,      X,      "",                ""},
        {GDK_KEY_asciitilde,    S,      X,      "",                "\e[27;2;126~"},
        {GDK_KEY_grave,         C,      X,      "",                "\e[27;5;96~"},
        {GDK_KEY_grave,         A,      X,      "",                "\e[27;3;96~"},
        {GDK_KEY_asciitilde,    S|C,    X,      "",                "\e[27;6;126~"},
        {GDK_KEY_asciitilde,    S|A,    X,      "",                "\e[27;4;126~"},
        {GDK_KEY_grave,         C|A,    X,      "",                "\e[27;7;96~"},
        {GDK_KEY_asciitilde,    S|C|A,  X,      "",                "\e[27;8;126~"},
        {GDK_KEY_minus,         0,      X,      "",                ""},
        {GDK_KEY_underscore,    S,      X,      "",                "\e[27;2;95~"},
        {GDK_KEY_minus,         C,      X,      "",                "\e[27;5;45~"}, /* xterm 1: CSI 27;5;45~ */
        {GDK_KEY_minus,         A,      X,      "",                "\e[27;3;45~"},
        {GDK_KEY_underscore,    S|C,    X,      "",                "\e[27;6;95~"},
        {GDK_KEY_underscore,    S|A,    X,      "",                "\e[27;4;95~"},
        {GDK_KEY_minus,         C|A,    X,      "",                "\e[27;7;45~"}, /* xterm 1: CSI 27;5;45~ */
        {GDK_KEY_underscore,    S|C|A,  X,      "",                "\e[27;8;95~"},
        {GDK_KEY_equal,         0,      X,      "",                ""},
        {GDK_KEY_plus,          S,      X,      "",                ""},
        {GDK_KEY_equal,         C,      X,      "\e[27;5;61~",     "\e[27;5;61~"},
        {GDK_KEY_equal,         A,      X,      "",                "\e[27;3;61~"},
        {GDK_KEY_plus,          S|C,    X,      "\e[27;6;43~",     "\e[27;6;43~"},
        {GDK_KEY_plus,          S|A,    X,      "",                "\e[27;4;43~"},
        {GDK_KEY_equal,         C|A,    X,      "\e[27;7;61~",     "\e[27;7;61~"}, /* xterm 1: CSI 27;5;61~ */
        {GDK_KEY_plus,          S|C|A,  X,      "\e[27;8;43~",     "\e[27;8;43~"}, /* xterm 1: CSI 27;6;43~ */
        {GDK_KEY_bracketleft,   0,      X,      "",                ""},
        {GDK_KEY_braceleft,     S,      X,      "",                "\e[27;2;123~"},
        {GDK_KEY_bracketleft,   C,      X,      "",                "\e[27;5;91~"},
        {GDK_KEY_bracketleft,   A,      X,      "",                "\e[27;3;91~"},
        {GDK_KEY_braceleft,     S|C,    X,      "",                "\e[27;6;123~"},
        {GDK_KEY_braceleft,     S|A,    X,      "",                "\e[27;4;123~"},
        {GDK_KEY_bracketleft,   C|A,    X,      "",                "\e[27;7;91~"},
        {GDK_KEY_braceleft,     S|C|A,  X,      "",                "\e[27;8;123~"},
        {GDK_KEY_bracketright,  0,      X,      "",                ""},
        {GDK_KEY_braceright,    S,      X,      "",                "\e[27;2;125~"},
        {GDK_KEY_bracketright,  C,      X,      "",                "\e[27;5;93~"},
        {GDK_KEY_bracketright,  A,      X,      "",                "\e[27;3;93~"},
        {GDK_KEY_braceright,    S|C,    X,      "",                "\e[27;6;125~"},
        {GDK_KEY_braceright,    S|A,    X,      "",                "\e[27;4;125~"},
        {GDK_KEY_bracketright,  C|A,    X,      "",                "\e[27;7;93~"},
        {GDK_KEY_braceright,    S|C|A,  X,      "",                "\e[27;8;125~"},
        {GDK_KEY_backslash,     0,      X,      "",                ""},
        {GDK_KEY_bar,           S,      X,      "",                "\e[27;2;124~"},
        {GDK_KEY_backslash,     C,      X,      "",                "\e[27;5;92~"},
        {GDK_KEY_backslash,     A,      X,      "",                "\e[27;3;92~"},
        {GDK_KEY_bar,           S|C,    X,      "",                "\e[27;6;124~"},
        {GDK_KEY_bar,           S|A,    X,      "",                "\e[27;4;124~"},
        {GDK_KEY_backslash,     C|A,    X,      "",                "\e[27;7;92~"},
        {GDK_KEY_bar,           S|C|A,  X,      "",                "\e[27;8;124~"},
        {GDK_KEY_semicolon,     0,      X,      "",                ""},
        {GDK_KEY_colon,         S,      X,      "",                ""},
        {GDK_KEY_semicolon,     C,      X,      "\e[27;5;59~",     "\e[27;5;59~"},
        {GDK_KEY_semicolon,     A,      X,      "",                "\e[27;3;59~"},
        {GDK_KEY_colon,         S|C,    X,      "\e[27;6;58~",     "\e[27;6;58~"},
        {GDK_KEY_colon,         S|A,    X,      "",                "\e[27;4;58~"},
        {GDK_KEY_semicolon,     C|A,    X,      "\e[27;7;59~",     "\e[27;7;59~"}, /* xterm 1: CSI 27;5;59~ */
        {GDK_KEY_colon,         S|C|A,  X,      "\e[27;8;58~",     "\e[27;8;58~"}, /* xterm 1: CSI 27;6;58~ */
        {GDK_KEY_apostrophe,    0,      X,      "",                ""},
        {GDK_KEY_quotedbl,      S,      X,      "",                ""},
        {GDK_KEY_apostrophe,    C,      X,      "\e[27;5;39~",     "\e[27;5;39~"},
        {GDK_KEY_apostrophe,    A,      X,      "",                "\e[27;3;39~"},
        {GDK_KEY_quotedbl,      S|C,    X,      "\e[27;6;34~",     "\e[27;6;34~"},
        {GDK_KEY_quotedbl,      S|A,    X,      "",                "\e[27;4;34~"},
        {GDK_KEY_apostrophe,    C|A,    X,      "\e[27;7;39~",     "\e[27;7;39~"}, /* xterm 1: CSI 27;5;39~ */
        {GDK_KEY_quotedbl,      S|C|A,  X,      "\e[27;8;34~",     "\e[27;8;34~"}, /* xterm 1: CSI 27;6;34~ */
        {GDK_KEY_comma,         0,      X,      "",                ""},
        {GDK_KEY_less,          S,      X,      "",                ""},
        {GDK_KEY_comma,         C,      X,      "\e[27;5;44~",     "\e[27;5;44~"},
        {GDK_KEY_comma,         A,      X,      "",                "\e[27;3;44~"},
        {GDK_KEY_less,          S|C,    X,      "\e[27;6;60~",     "\e[27;6;60~"},
        {GDK_KEY_less,          S|A,    X,      "",                "\e[27;4;60~"},
        {GDK_KEY_comma,         C|A,    X,      "\e[27;7;44~",     "\e[27;7;44~"}, /* xterm 1: CSI 27;5;44~ */
        {GDK_KEY_less,          S|C|A,  X,      "\e[27;8;60~",     "\e[27;8;60~"}, /* xterm 1: CSI 27;6;60~ */
        {GDK_KEY_period,        0,      X,      "",                ""},
        {GDK_KEY_greater,       S,      X,      "",                ""},
        {GDK_KEY_period,        C,      X,      "\e[27;5;46~",     "\e[27;5;46~"},
        {GDK_KEY_period,        A,      X,      "",                "\e[27;3;46~"},
        {GDK_KEY_greater,       S|C,    X,      "\e[27;6;62~",     "\e[27;6;62~"},
        {GDK_KEY_greater,       S|A,    X,      "",                "\e[27;4;62~"},
        {GDK_KEY_period,        C|A,    X,      "\e[27;7;46~",     "\e[27;7;46~"}, /* xterm 1: CSI 27;5;46~ */
        {GDK_KEY_greater,       S|C|A,  X,      "\e[27;8;62~",     "\e[27;8;62~"}, /* xterm 1: CSI 27;6;62~ */
        {GDK_KEY_slash,         0,      X,      "",                ""},
        {GDK_KEY_question,      S,      X,      "",                ""},
        {GDK_KEY_slash,         C,      X,      "",                "\e[27;5;47~"},
        {GDK_KEY_slash,         A,      X,      "",                "\e[27;3;47~"},
        {GDK_KEY_question,      S|C,    X,      "",                "\e[27;6;63~"}, /* xterm 1: CSI 27;6;63~ */
        {GDK_KEY_question,      S|A,    X,      "",                "\e[27;4;63~"},
        {GDK_KEY_slash,         C|A,    X,      "",                "\e[27;7;47~"},
        {GDK_KEY_question,      S|C|A,  X,      "",                "\e[27;8;63~"}, /* xterm 1: CSI 27;6;63~ */
        {GDK_KEY_space,         0,      X,      "",                ""},
        {GDK_KEY_space,         S,      X,      "",                "\e[27;2;32~"},
        {GDK_KEY_space,         C,      X,      "",                "\e[27;5;32~"},
        {GDK_KEY_space,         A,      X,      "",                "\e[27;3;32~"},
        {GDK_KEY_space,         S|C,    X,      "",                "\e[27;6;32~"},
        {GDK_KEY_space,         S|A,    X,      "",                "\e[27;4;32~"},
        {GDK_KEY_space,         C|A,    X,      "",                "\e[27;7;32~"},
        {GDK_KEY_space,         S|C|A,  X,      "",                "\e[27;8;32~"}, /* xterm 1: CSI 27;6;32~ */
        {GDK_KEY_Tab,           0,      X,      "",                ""},
        {GDK_KEY_ISO_Left_Tab,  S,      X,      "",                ""},
        {GDK_KEY_Tab,           C,      X,      "\e[27;5;9~",      "\e[27;5;9~"},
        {GDK_KEY_Tab,           A,      X,      "",                "\e[27;3;9~"},
        {GDK_KEY_ISO_Left_Tab,  S|C,    X,      "\e[27;6;9~",      "\e[27;6;9~"}, /* xterm 1: unchanged */
        {GDK_KEY_ISO_Left_Tab,  S|A,    X,      "",                "\e[27;4;9~"},
        {GDK_KEY_Tab,           C|A,    X,      "\e[27;7;9~",      "\e[27;7;9~"}, /* xterm 1: unchanged */
        {GDK_KEY_ISO_Left_Tab,  S|C|A,  X,      "\e[27;8;9~",      "\e[27;8;9~"}, /* xterm 1: unchanged */
        {GDK_KEY_Return,        0,      X,      "",                ""},
        {GDK_KEY_Return,        S,      X,      "\e[27;2;13~",     "\e[27;2;13~"},
        {GDK_KEY_Return,        C,      X,      "\e[27;5;13~",     "\e[27;5;13~"},
        {GDK_KEY_Return,        S|C,    X,      "\e[27;6;13~",     "\e[27;6;13~"},
        {GDK_KEY_Escape,        0,      X,      "",                ""},
        {GDK_KEY_Escape,        S,      X,      "",                "\e[27;2;27~"},
        {GDK_KEY_Escape,        C,      X,      "",                "\e[27;5;27~"},
        {GDK_KEY_Escape,        A,      X,      "",                "\e[27;3;27~"},
        {GDK_KEY_Escape,        S|C,    X,      "",                "\e[27;6;27~"},
        {GDK_KEY_Escape,        S|A,    X,      "",                "\e[27;4;27~"}, /* xterm 1: CSI 27;2;27~ */
        {GDK_KEY_Escape,        C|A,    X,      "",                "\e[27;7;27~"}, /* xterm 1: CSI 27;5;27~ */
        {GDK_KEY_Escape,        S|C|A,  X,      "",                "\e[27;8;27~"}, /* xterm 1: CSI 27;6;27~ */
        {GDK_KEY_BackSpace,     0,      "\177", "",                ""},
        {GDK_KEY_BackSpace,     S,      "\177", "",                "\e[27;2;127~"},
        {GDK_KEY_BackSpace,     C,      "\010", "",                ""},
        {GDK_KEY_BackSpace,     A,      "\177", "",                "\e[27;3;127~"},
        {GDK_KEY_BackSpace,     S|C,    "\010", "",                "\e[27;6;8~"},
        {GDK_KEY_BackSpace,     S|A,    "\177", "",                "\e[27;4;127~"},
        {GDK_KEY_BackSpace,     C|A,    "\010", "",                "\e[27;7;8~"},
        {GDK_KEY_BackSpace,     S|C|A,  "\010", "",                "\e[27;8;8~"},

        /* Keypad and function keys are not affected */
        {GDK_KEY_KP_Add,        C,      X,      "",                ""},
        {GDK_KEY_KP_5,          S|C,    X,      "",                ""},
        {GDK_KEY_F1,            S|C,    X,      "",                ""},

        /* Non-ASCII characters */
        {GDK_KEY_Cyrillic_ef,   C,      X,      "\e[27;5;1092~",   "\e[27;5;1092~"},
        {GDK_KEY_Cyrillic_EF,   S,      X,      "",                ""},
        {GDK_KEY_Cyrillic_ef,   A,      X,      "",                "\e[27;3;1092~"},

        /* BackSpace bound to the delete sequence */
        {GDK_KEY_BackSpace,     S|A,    "\e[3~","",                ""},
};

static void
test_modify_other_keys(void const* data)
{
        auto const* test = static_cast<ModifyOtherKeysTest const*>(data);

        for (auto level = 0; level <= 2; ++level) {
                auto const expected = level == 1 ? test->level1 :
                                      level == 2 ? test->level2 : ""sv;

                auto normal = g_strndup(test->normal.data(), test->normal.size());
                auto normal_length = gsize{test->normal.size()};
                auto const modified = _vte_keymap_key_modify_other_keys(test->keyval,
                                                                        test->modifiers,
                                                                        level,
                                                                        &normal,
                                                                        &normal_length);

                auto const result = std::string{normal, normal_length};
                auto const wanted = std::string{modified ? expected : test->normal};
                g_assert_cmpint(modified, ==, !expected.empty());
                g_assert_cmpstr(result.c_str(), ==, wanted.c_str());

                g_free(normal);
        }
}

int
main(int argc,
     char* argv[])
{
        g_test_init(&argc, &argv, nullptr);

        for (auto i = 0u; i < G_N_ELEMENTS(modify_other_keys_tests); ++i) {
                auto const* test = &modify_other_keys_tests[i];

                char path[128];
                g_snprintf(path, sizeof(path), "/vte/keymap/modify-other-keys/%03u/%s/%u",
                           i, gdk_keyval_name(test->keyval), test->modifiers);
                g_test_add_data_func(path, test, test_modify_other_keys);
        }

        return g_test_run();
}
