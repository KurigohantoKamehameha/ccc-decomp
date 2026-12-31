#include "game_text.h"

#include "game/font_globals.h"
#include "game/glyph_map_funcs.h"

#include <string.h>

static const int LONGEST = 4;

struct Glyph {
    short code;
    char bytes[LONGEST];
};

struct GlyphTable {
    int count;
    Glyph glyphs[1];
};

static int GetLength(const char *text)
{
    const unsigned char first = *text;
    const int length = first < 0x80 ? 1 : first < 0xE0 ? 2 : first < 0xF0 ? 3 : 4;
    for (int i = 1; i < length; i++) {
        if (!text[i])
            return i;
    }
    return length;
}

static int FindCode(const char *text, int length)
{
    const GlyphTable *table = (const GlyphTable *)GlyphMap_GetTable(&g_GlyphMap1);
    char wanted[LONGEST] = {0};
    memcpy(wanted, text, length);
    for (int i = 0; table && i < table->count; i++) {
        if (!strncmp(table->glyphs[i].bytes, wanted, LONGEST))
            return (unsigned short)table->glyphs[i].code;
    }
    return 0;
}

void GameText_Convert(const char *from, char *to, int size)
{
    char *end = to + size - 1;
    while (*from) {
        const int length = GetLength(from);
        // The first letters are the same in both.
        const int code = length == 1 ? (unsigned char)*from : FindCode(from, length);
        from += length;
        if (to + 2 > end)
            break;
        if (code > 0xFF)
            *to++ = (char)(code >> 8);
        if (code)
            *to++ = (char)code;
    }
    *to = 0;
}
