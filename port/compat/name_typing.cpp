#include "name_typing.h"

#include "english.h"

#include "game/char_table_funcs.h"
#include "game/font_globals.h"
#include "game/glyph_map_funcs.h"
#include "game/layout_funcs.h"
#include "game/name_entry_funcs.h"
#include "game/name_request.h"
#include "game/pad.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"
#include "game/string_list_funcs.h"

#include "../platform/platform.h"

#include <string.h>

// As in NameEntry.cpp
#define NAME_LENGTH BY_LANGUAGE(4, ENGLISH_NAME)
#define LETTER_BYTES BY_LANGUAGE(2, 1)
#define TABLE_ROWS 58
// Where the names are on the screen
#define NAME_LEFT 116
#define NAME_TOP 56
#define NICK_TOP 79
#define FIRST_TABLE_PART "tab_base00"
#define LAST_TABLE_PART "select_add01"

// The list of the font: the game's code of every character, and the same in UTF-8.
struct Glyph {
    short code;
    char bytes[4];
};

struct GlyphTable {
    int count;
    Glyph glyphs[1];
};

// The one with full width, as all characters of a name are.
static void Widen(char *text)
{
    const unsigned char c = text[0];
    if (c > ' ' && c < 0x7F) {
        const int wide = 0xFF00 + c - ' ';
        text[0] = (char)0xEF;
        text[1] = (char)(0x80 | (wide >> 6 & 0x3F));
        text[2] = (char)(0x80 | (wide & 0x3F));
        text[3] = 0;
    }
}

static bool FindLetter(const char *text, char *letter)
{
    const GlyphTable *table = (const GlyphTable *)GlyphMap_GetTable(&g_GlyphMap1);
    for (int i = 0; table && i < table->count; i++) {
        if (!strncmp(table->glyphs[i].bytes, text, sizeof(table->glyphs[i].bytes))) {
            letter[0] = (char)(table->glyphs[i].code >> 8);
            letter[1] = (char)table->glyphs[i].code;
            return true;
        }
    }
    return false;
}

// Only what the player could also choose from the table can be saved and shown everywhere.
static bool IsOffered(NameEntry *entry, const char *letter)
{
    unsigned int place[2];
    const int row = entry->kanjiRow;
    for (int i = 0; i < TABLE_ROWS; i++) {
        const char *text = StringList_Find(entry->strings, i);
        for (int k = 0; text && text[k] && text[k + 1]; k += 2) {
            if (!memcmp(text + k, letter, LETTER_BYTES))
                return true;
        }
    }
    if (Language_Get() == LANGUAGE_ENGLISH)
        return false;
    const bool isFound = NameEntry_FindKanjiRow(entry, letter, place) == 1;
    entry->kanjiRow = row;
    return isFound;
}

// A full family name goes on to the given name by itself. An Enter right after it has nothing left to do.
static bool s_HasMovedOn;
static bool s_IsNick;
static bool s_IsTableHidden;

struct Field {
    char *name;
    int *cursor;
};

static Field GetField(NameEntry *entry, bool isNick)
{
    Field field;
    field.name = isNick ? entry->params.nickName : entry->edited ? entry->params.givenName : entry->params.familyName;
    field.cursor = isNick ? &entry->nickCursor : entry->edited ? &entry->givenCursor : &entry->familyCursor;
    return field;
}

static void Write(NameEntry *entry, bool isNick, const char *letter)
{
    Field field = GetField(entry, isNick);
    if (*field.cursor >= NAME_LENGTH) {
        Se_Play(SE_REFUSED);
        return;
    }
    memcpy(field.name + *field.cursor * LETTER_BYTES, letter, LETTER_BYTES);
    ++*field.cursor;
    if (!isNick && !entry->edited && *field.cursor == NAME_LENGTH)
        s_HasMovedOn = entry->edited = 1;
    Se_Play(SE_ENTER_CHAR);
}

static void Erase(NameEntry *entry, bool isNick)
{
    Field field = GetField(entry, isNick);
    if (!isNick && entry->edited && !*field.cursor) {
        entry->edited = 0;
        field = GetField(entry, isNick);
    }
    if (!*field.cursor)
        return;
    --*field.cursor;
    memcpy(field.name + *field.cursor * LETTER_BYTES, BY_LANGUAGE(g_NameEntryBlankChar, " "), LETTER_BYTES);
    Se_Play(SE_CANCEL);
}

static void Press(int button, int source)
{
    g_Pad.btn[button].pressed = g_Pad.btn[source].pressed;
}

// Without the table there is nothing to choose: left and right move in the name, and one press goes back.
static void ChangeButtons(NameEntry *entry)
{
    static const unsigned char unused[] = {PAD_CIRCLE, PAD_TRIANGLE, PAD_SQUARE, PAD_UP, PAD_DOWN, PAD_LEFT, PAD_RIGHT};
    Press(PAD_L, PAD_LEFT);
    Press(PAD_R, PAD_RIGHT);
    for (unsigned int i = 0; i < sizeof(unused); i++) {
        g_Pad.btn[unused[i]].pressed = PAD_IDLE;
        g_Pad.btn[unused[i]].held = 0;
    }
    entry->column = 0;
    entry->tab = 3;
    entry->tableMode = 0;
}

static void ShowTable(NameEntry *entry, bool isShown)
{
    static const char *const help[] = {"help_00", "help_01", "help_02", "help_03"};
    Layout *layout = &entry->layout;
    const int last = Layout_FindPart(layout, LAST_TABLE_PART);
    for (int i = Layout_FindPart(layout, FIRST_TABLE_PART); i >= 0 && i <= last; i++)
        Layout_ShowPart(layout, i, isShown);
    for (int i = 0; i < 4; i++)
        Layout_ShowPartNamed(layout, help[i], isShown);
}

bool NameTyping_HidesTable(void)
{
    return Platform_GetDevice() == PLATFORM_DEVICE_KEYBOARD;
}

static void Confirm()
{
    g_Pad.btn[PAD_CIRCLE].pressed = PAD_PRESSED;
}

// Goes on to the given name, or presses the button at the end of the table.
static void Finish(NameEntry *entry, bool isNick)
{
    if (!isNick && !entry->edited && entry->familyCursor) {
        entry->edited = 1;
        Se_Play(SE_CURSOR);
        return;
    }
    entry->column = 0;
    entry->tab = 4;
    Confirm();
}

void NameTyping_Update(NameEntry *entry, NameTypingField typed, bool isReady)
{
    const bool isNick = s_IsNick = typed == NAME_TYPING_NICK;
    char text[PLATFORM_TEXT_SIZE];
    char letter[2];
    const int x = (int)entry->cursorOffset.x + NAME_LEFT;
    static const PlatformTyping typings[LANGUAGE_COUNT] = {PLATFORM_TYPING_JAPANESE, PLATFORM_TYPING_LATIN, PLATFORM_TYPING_CHINESE};
    Platform_SetTyping(typed == NAME_TYPING_NONE ? PLATFORM_TYPING_OFF : typings[Language_Get()], x, isNick ? NICK_TOP : NAME_TOP);
    if (typed == NAME_TYPING_NONE) {
        if (Platform_GetDevice() == PLATFORM_DEVICE_KEYBOARD && g_Pad.btn[PAD_START].pressed == PAD_PRESSED)
            Confirm();
        return;
    }
    if (NameTyping_HidesTable())
        ChangeButtons(entry);
    if (!isReady || !Platform_ReadText(text))
        return;
    const bool hasMovedOn = s_HasMovedOn;
    s_HasMovedOn = false;
    if (text[0] == '\b') {
        Erase(entry, isNick);
    } else if (text[0] == '\n' || !strcmp(text, " ") || !strcmp(text, "\xE3\x80\x80")) {
        // A space separates the two names.
        if (hasMovedOn)
            return;
        if (text[0] == '\n' || (!isNick && !entry->edited && entry->familyCursor))
            Finish(entry, isNick);
    } else {
        const bool isEnglish = Language_Get() == LANGUAGE_ENGLISH;
        if (isEnglish)
            letter[0] = text[0];
        else
            Widen(text);
        if ((isEnglish ? text[0] > ' ' && !text[1] : FindLetter(text, letter)) && IsOffered(entry, letter))
            Write(entry, isNick, letter);
        else
            Se_Play(SE_REFUSED);
    }
}

// The help is written in the font of the game, which has its own code for every character.
static void DrawHelp(NameEntry *entry, float x, float y, const char *text)
{
    const LayoutColor color = Layout_GetPartColorNamed(&entry->layout, "font_04");
    char converted[128];
    unsigned int size = 0;
    while (*text && size + 2 < sizeof(converted)) {
        char character[PLATFORM_TEXT_SIZE] = {0};
        int length = 1;
        while ((text[length] & 0xC0) == 0x80 && length < PLATFORM_TEXT_SIZE - 1)
            length++;
        memcpy(character, text, length);
        text += length;
        if (length == 1)
            converted[size++] = character[0];
        else if (FindLetter(character, converted + size))
            size += 2;
    }
    converted[size] = 0;
    Vec2 pos = {x, y};
    Vec2 letterSize = {13, 13};
    Layout_DrawText(&entry->layout, &pos, &letterSize, converted, color.word, 0, 3);
}

void NameTyping_Draw(NameEntry *entry)
{
    static const char *const help[LANGUAGE_COUNT][4] = {
        {"Enter：決定", "Space：次へ", "Tab：おまかせ", "Esc：戻る"}, {"Enter: OK", "Space: next", "Tab: automatic", "Esc: back"},
        {"Enter：确定", "Space：下一项", "Tab：自动", "Esc：返回"}};
    if (s_IsTableHidden != NameTyping_HidesTable()) {
        s_IsTableHidden = !s_IsTableHidden;
        ShowTable(entry, !s_IsTableHidden);
    }
    if (!NameTyping_HidesTable() || !entry->tableOpen)
        return;
    for (int i = 0; i < 4; i++) {
        // A nickname has only one part.
        if (i != 1 || !s_IsNick)
            DrawHelp(entry, i % 2 * 130 + 24, i / 2 * 20 + 130, help[Language_Get()][i]);
    }
}

void NameTyping_Close(void)
{
    s_IsTableHidden = false;
    Platform_SetTyping(PLATFORM_TYPING_OFF, 0, 0);
}
