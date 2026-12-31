#include "game/addr.h"
#include "game/by_language.h"
#include "game/unsized.h"
#include "game/cha_data_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/chara_ids.h"
#include "game/flag_funcs.h"
#include "game/font_globals.h"
#include "game/gfx_cmd_funcs.h"
#include "game/gfx_cmd_globals.h"
#include "game/gfx_cmds.h"
#include "game/gfx_funcs.h"
#include "game/gfx_vertex.h"
#include "game/glyph_map_funcs.h"
#include "game/item_funcs.h"
#include "game/item_param_funcs.h"
#include "game/libc_funcs.h"
#include "game/psp_funcs.h"
#include "game/save.h"
#include "game/tex_bank.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_ref.h"
#include "game/text_buf_funcs.h"
#include "game/text_field_funcs.h"
#include "game/text_funcs.h"
#include "game/text_globals.h"
#include "game/vec.h"

#ifdef CCC_PORT
#include "button_names.h"
#endif

extern "C" {
extern int g_TextDefaultColor;
extern char s_RUBS[UNSIZED];
}

int Text_MeasureExpanded(unsigned char *text, int maxLine)
{
    int length;
    char *expanded;
    if (text == 0)
        return 0;
    length = Text_Parse((char *)text, -1, -1, -1, -1, 0, 0, 0, 0, &length, 10);
    expanded = TextBuf_Reserve(length + 1);
    expanded = (char *)Text_Expand((char *)text, expanded, length + 1);
    return Text_Parse(expanded, -1, -1, -1, maxLine, 0, 0, 0, 0, 0, 10);
}

int Text_Measure(const char *str, int maxChars, int maxLine)
{
    int result = 0;
    int length;
    if (!str)
        return 0;
    length = Text_Parse(str, -1, -1, -1, -1, 0, 0, 0, 0, &length, 10);
    str = Text_Expand(str, TextBuf_Reserve(length + 1), length + 1);
    Text_Parse(str, maxChars, -1, -1, maxLine, &result, 0, 0, 0, 0, BY_LANGUAGE(10, ENGLISH_LETTER));
    return result;
}

void Text_DrawVec(const Vec2 *origin, const Vec2 *scale, const Vec2 *clip, const char *text, unsigned int color,
    int font, int style, int align)
{
    Vec2 at = *clip;
    Vec2 pos = *origin;
    Vec2 size = *scale;
    Vec2 scaled = size;
    Text_Draw(
        pos.x, pos.y, scaled.x, scaled.y, (int)at.x, (int)at.y, text, align, color, 0, 0x200000, font, style, 0, 0);
}

void Text_DrawFormattedVec(const Vec2 *origin, const Vec2 *scale, const Vec2 *clip, const char *format, int align,
    int color, int font, int style, int limit)
{
    float left = origin->x;
    float top = origin->y;
    float width = scale->x;
    float height = scale->y;
    int x = (int)clip->x;
    int y = (int)clip->y;
    Text_DrawFormatted(
        left, top, width, height, x, y, 0, 0, 0, align, format, limit, color, 0, 0x200000, font, style, 0, 0);
}

#define false 0

bool Text_HasRuby(char *text)
{
    char *ruby;

    if (text == 0x0) {
        return false;
    }
    ruby = strstr(text, s_RUBS);
    return ruby != 0x0;
}

void Text_CopyBytes(char *dst, const char *src, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        *dst = *src;
        dst++;
        src++;
    }
}

void Text_SetNumberVar(int index, int value)
{
    g_TextNumberVars[index] = value;
}

int Text_GetNumberVar(int i)
{
    return g_TextNumberVars[i];
}

int Text_Draw(float x, float y, float scaleX, float scaleY, int charWidth, int charHeight, const char *str, int align,
    unsigned int color, int blend, unsigned int image, int layer, int priority, Addr font, Addr rubyFont)
{
#ifdef CCC_PORT
    str = English_Follow(str);
#endif
    if (str) {
        struct GfxTextCmd *cmd = (GfxTextCmd *)GfxCmd_New(0x58);
        if (cmd) {
            int len;
            int i;
            GfxCmd_Push((GfxCmd *)cmd, layer, priority);
            cmd->type = 4;
            cmd->scaleX = scaleX;
            cmd->scaleY = scaleY;
            cmd->x = (float)(int)x;
            cmd->y = (float)(int)y;
            cmd->align = align;
            cmd->blend = blend;
            cmd->image = image;
            cmd->wrap = -1;
            cmd->fadeSpan = 0;
            cmd->charDelay = 0;
            cmd->time = -1;
            cmd->color = color;
            cmd->charTimes = 0;
            cmd->font = (Font *)font;
            cmd->rubyFont = (Font *)rubyFont;
            if (charWidth == -1)
                cmd->charWidth = 0x10;
            else
                cmd->charWidth = charWidth;
            if (charHeight == -1)
                cmd->charHeight = 0x18;
            else
                cmd->charHeight = charHeight;
            cmd->glyphCount = Text_Parse(str, cmd->charWidth, cmd->charHeight, -1, -1, 0, 0, 0, 0, &len, 10);
            cmd->text = Text_Expand(str, 0, len + 1);
            cmd->vertices = sceGuGetMemory(cmd->glyphCount * 0x60);
            for (i = 0; i < cmd->glyphCount * 4; i++) {
                (cmd->vertices)[i].color = color;
            }
            return 1;
        }
    }
    return 0;
}

int Text_DrawTwoColor(float x, float y, float scaleX, float scaleY, int charWidth, int charHeight, const char *str,
    int align, unsigned int topColor, unsigned int bottomColor, int blend, unsigned int image, int layer, int priority,
    Addr font, Addr rubyFont)
{
    struct GfxTextCmd *cmd = (GfxTextCmd *)GfxCmd_New(0x58);
    if (cmd) {
        int len;
        int i;
        GfxCmd_Push((GfxCmd *)cmd, layer, priority);
        cmd->type = 4;
        {
            cmd->x = (float)(int)x;
            cmd->y = (float)(int)y;
            cmd->scaleX = scaleX;
            cmd->scaleY = scaleY;
            cmd->blend = blend;
            cmd->image = image;
        }
        cmd->align = align;
        cmd->wrap = -1;
        cmd->fadeSpan = 0;
        cmd->charDelay = 0;
        cmd->time = -1;
        cmd->color = topColor;
        cmd->charTimes = 0;
        cmd->font = (Font *)font;
        cmd->rubyFont = (Font *)rubyFont;
        if (charWidth == -1)
            cmd->charWidth = 0x10;
        else
            cmd->charWidth = charWidth;
        if (charHeight == -1)
            cmd->charHeight = 0x18;
        else
            cmd->charHeight = charHeight;
        cmd->glyphCount = Text_Parse(str, 0x10, 0x18, -1, -1, 0, 0, 0, 0, &len, 10);
        cmd->text = Text_Expand(str, 0, len + 1);
        cmd->vertices = sceGuGetMemory(cmd->glyphCount * 0x60);
        for (i = 0; i < cmd->glyphCount * 4; i += 4) {
            cmd->vertices[i].color = topColor;
            cmd->vertices[i + 1].color = topColor;
            cmd->vertices[i + 2].color = bottomColor;
            cmd->vertices[i + 3].color = bottomColor;
        }
        return 1;
    }
    return 0;
}

#ifdef CCC_PORT
extern int g_Vars[];
#define VARS g_Vars
#else
#define VARS ((int *)0x08B2924C)
#endif
#define SJIS(c)                                                                                                        \
    (((unsigned char)(c) >= 0x81 && (unsigned char)(c) < 0xA0) ||                                                      \
        ((unsigned char)(c) >= 0xE0 && (unsigned char)(c) < 0xFD))

typedef struct SkillTag {
    char mark[3];
    char id[3];
} SkillTag;

typedef struct ValueTag {
    char mark[5];
    char id[2];
} ValueTag;

typedef struct ItemVarTag {
    char mark[5];
    char kind[2];
    char id[2];
} ItemVarTag;

typedef struct ItemTag {
    char mark[5];
    char kind[3];
    char id;
} ItemTag;

typedef struct ServantTag {
    char mark[4];
} ServantTag;

typedef struct NickTag {
    char mark[5];
} NickTag;

typedef struct FamilyTag {
    char mark[7];
} FamilyTag;

typedef struct GivenTag {
    char mark[6];
} GivenTag;

typedef struct VarTag {
    char mark[4];
    char id[3];
} VarTag;

typedef struct FlagTag {
    char mark[4];
    char id[4];
} FlagTag;

#define SKIP(T) p = (const char *)((const T *)p + 1)
#define COPY(n)                                                                                                        \
    Text_CopyBytes(dst, p, n);                                                                                         \
    p += n;                                                                                                            \
    dst += n
#define PUT(s)                                                                                                         \
    {                                                                                                                  \
        int len = strlen(s);                                                                                           \
        int i;                                                                                                         \
        for (i = 0; i < len; i++) {                                                                                    \
            *dst = (s)[i];                                                                                             \
            dst++;                                                                                                     \
        }                                                                                                              \
    }

char *Text_Expand(const char *src, char *out, int size)
{
    char *start = out;
    char *dst;
    int skip = 0;
    const char *p = src;
#ifdef CCC_PORT
    p = src = ButtonNames_Follow(src);
#endif
    if (!out)
        start = (char *)GfxCmd_New(size);
    dst = start;
    while (*p) {
        char c = *p;
        if (SJIS(c)) {
            if (skip) {
                COPY(2);
                continue;
            }
            COPY(2);
            continue;
        }
        switch (c) {
        case '#':
            if (p[1] == 'C') {
                if (p[2] == 'D' && p[3] == 'E' && p[4] == 'F') {
                    COPY(5);
                    continue;
                }
                COPY(11);
                continue;
            }
            if (p[1] == 'R') {
                if (p[2] == 'E' && p[3] == 'N' && p[4] == 'D') {
                    COPY(5);
                    continue;
                }
                if (p[2] == 'U' && p[3] == 'B') {
                    if (p[4] == 'E') {
                        skip = 0;
                        COPY(5);
                        continue;
                    }
                    if (p[4] == 'S') {
                        skip = 1;
                        COPY(5);
                        continue;
                    }
                }
                COPY(11);
                continue;
            }
            if (p[1] == 'S' && p[2] == 'V' && p[3] == 'T' && p[4] == '[') {
                const char *end = strstr(p, "]#");
                if (end) {
                    const char *option;
                    switch (g_Save.chosenServantId) {
                    case CHARA_SABER:
                        option = p + 5;
                        break;
                    case CHARA_ARCHER:
                        option = strstr(p, "][") + 2;
                        break;
                    case CHARA_CASTER:
                        option = strstr(p, "][") + 2;
                        option = strstr(option, "][") + 2;
                        break;
                    default:
                        option = strstr(p, "][") + 2;
                        option = strstr(option, "][") + 2;
                        option = strstr(option, "][") + 2;
                        break;
                    }
                    for (;;) {
                        if (SJIS(*option)) {
                            *dst = *option;
                            option++;
                            dst++;
                        } else if (*option == ']')
                            break;
                        *dst = *option;
                        option++;
                        dst++;
                    }
                    {
                        int skipped = end + 2 - p;
                        p += skipped;
                    }
                } else {
                    p += 2;
                }
            } else if (p[1] == 'S' && p[2] == 'V' && p[3] == 'T') {
                const char *name = (const char *)CharaId_GetClassName(g_Save.chosenServantId);
                if (name) {
                    PUT(name);
                    SKIP(ServantTag);
                    continue;
                }
            } else if (p[1] == 'S' && p[2] == 'K') {
                char num[4];
                const char *name;
                num[0] = p[3];
                num[1] = p[4];
                num[2] = p[5];
                num[3] = 0;
                name = ChaData_Text0(atoi(num));
                if (name) {
                    PUT(name);
                    SKIP(SkillTag);
                    continue;
                }
            } else if (p[1] == 'S') {
                COPY(3);
            } else if (p[1] == 'T' && p[2] == 'V' && p[3] == 'A' && p[4] == 'L') {
                char num[32];
                num[0] = p[5];
                num[1] = p[6];
                num[2] = 0;
                sprintf(num, "%d", g_TextNumberVars[atoi(num)]);
                PUT(num);
                SKIP(ValueTag);
                continue;
            } else if (p[1] == 'T' && p[2] == 'I' && p[3] == 'T' && p[4] == 'M') {
                char num[4];
                int kind;
                const char *name;
                num[0] = p[5];
                num[1] = p[6];
                num[2] = 0;
                kind = g_TextNumberVars[atoi(num)];
                num[0] = p[7];
                num[1] = p[8];
                num[2] = 0;
                name = ItemParam_FindData(kind, g_TextNumberVars[atoi(num)]);
#ifdef CCC_PORT
                name = English_Follow(name);
#endif
                if (name)
                    PUT(name);
                SKIP(ItemVarTag);
                continue;
            } else if (p[1] == 'T' && p[2] == 'R' && p[3] == 'G') {
                char num[4];
                char ch = p[4];
                num[1] = 0;
                num[0] = ch;
                ch = '#';
                *dst = ch;
                dst++;
                *dst = 'S';
                dst++;
                *dst = 'P';
                dst++;
                *dst = '2';
                p += 5;
                dst++;
                if (Item_HasRoundItem(atoi(num))) {
                    *dst = '3';
                    dst++;
                } else {
                    *dst = '4';
                    dst++;
                }
                continue;
            } else if (p[1] == 'T') {
                COPY(3);
            } else if (p[1] == 'I' && p[2] == 'T' && p[3] == 'E' && p[4] == 'M') {
                char num[4];
                int kind;
                const char *name;
                num[0] = p[5];
                num[1] = p[6];
                num[2] = p[7];
                num[3] = 0;
                kind = atoi(num);
                num[0] = p[8];
                num[1] = 0;
                name = ItemParam_FindData(kind, atoi(num));
#ifdef CCC_PORT
                name = English_Follow(name);
#endif
                if (name)
                    PUT(name);
                SKIP(ItemTag);
                continue;
            } else if (p[1] == 'F' && p[2] == 'A' && p[3] == 'M' && p[4] == 'I' && p[5] == 'L' && p[6] == 'Y') {
                PUT(g_Save.familyName);
                SKIP(FamilyTag);
                continue;
            } else if (p[1] == 'G') {
                if (p[2] == 'I' && p[3] == 'V' && p[4] == 'E' && p[5] == 'N') {
                    PUT(g_Save.givenName);
                    SKIP(GivenTag);
                    continue;
                }
            } else if (p[1] == 'N') {
                if (p[2] == 'I' && p[3] == 'C' && p[4] == 'K') {
                    PUT(g_Save.nickName);
                    SKIP(NickTag);
                    continue;
                }
            } else if (p[1] == 'V' && p[2] == 'A' && p[3] == 'L') {
                char num[32];
                num[0] = p[4];
                num[1] = p[5];
                num[2] = p[6];
                num[3] = 0;
                sprintf(num, "%d", VARS[atoi(num)]);
                PUT(num);
                SKIP(VarTag);
                continue;
            } else if (p[1] == 'F' && p[2] == 'L' && p[3] == 'G') {
                char num[32];
                num[0] = p[4];
                num[1] = p[5];
                num[2] = p[6];
                num[3] = p[7];
                num[4] = 0;
                sprintf(num, "%d", Flag_Get(atoi(num)));
                PUT(num);
                SKIP(FlagTag);
                continue;
            } else if (p[1] == '[') {
                const char *end = strstr(p, "]#");
                if (end) {
                    const char *option;
                    if (g_Save.playerProfile == 0)
                        option = p + 2;
                    else
                        option = strstr(p, "][") + 2;
                    for (;;) {
                        if (SJIS(*option)) {
                            *dst = *option;
                            option++;
                            dst++;
                        } else if (*option == ']')
                            break;
                        *dst = *option;
                        option++;
                        dst++;
                    }
                    {
                        int skipped = end + 2 - p;
                        p += skipped;
                    }
                } else {
                    p += 2;
                }
            } else if (p[1] == 'S' && p[2] == 'P') {
                COPY(5);
                continue;
            }
            break;
        case '\n':
        case '\r':
            break;
        case ' ':
            if (skip) {
                COPY(1);
                continue;
            }
            break;
        default:
            if (skip) {
                COPY(1);
                continue;
            }
            break;
        }
        COPY(1);
    }
    *dst = 0;
    return start;
}

#define ParseSKIP(k)                                                                                                   \
    p += k;                                                                                                            \
    bytes += k
#define GROW(k)                                                                                                        \
    if (width)                                                                                                         \
    *width += k
#define WAIT(k)                                                                                                        \
    if (time)                                                                                                          \
    *time += k

// A Japanese letter has two bytes, an English one has one.
#define NAME_SHIFT BY_LANGUAGE(1, 0)

int Text_Parse(const char *src, int charWidth, int charHeight, int wrap, int maxLine, int *width, int *lines,
    int charDelay, int *time, int *length, int space)
{
    const char *p = src;
    int count = 0;
    int skip = 0;
    int line = 0;
    int bytes = 0;
    int column = 0;
    int curWidth = charWidth;
    int curDelay;
#ifdef CCC_PORT
    if (Language_Get() == LANGUAGE_ENGLISH)
        curWidth = charWidth = 15;
    // Whoever wants the length is about to expand the text.
    if (length)
        p = src = ButtonNames_Follow(src);
#endif
    if (width)
        *width = 0;
    if (time)
        *time = 0;
    curDelay = charDelay;
    while (*p) {
        if (column == wrap) {
            if (line == maxLine) {
                if (lines)
                    *lines = line;
                if (length)
                    *length = bytes;
                return count;
            }
            if (maxLine != -1)
                count = 0;
            column = 0;
            if (width)
                *width = 0;
            line++;
        }
        if (SJIS(*p)) {
            if (skip) {
                bytes += 2;
                p += 2;
                continue;
            }
            GROW(curWidth);
            count++;
            column++;
            bytes += 2;
            WAIT(curDelay);
            p += 2;
            continue;
        }
        switch (*p) {
        case '#':
            if (p[1] == 'C') {
                if (p[2] == 'D' && p[3] == 'E' && p[4] == 'F') {
                    ParseSKIP(5);
                    continue;
                }
                ParseSKIP(11);
                continue;
            }
            if (p[1] == 'R') {
                if (p[2] == 'E' && p[3] == 'N' && p[4] == 'D') {
                    ParseSKIP(5);
                    continue;
                }
                if (p[2] == 'U' && p[3] == 'B') {
                    if (p[4] == 'E') {
                        skip = 0;
                        ParseSKIP(5);
                        continue;
                    }
                    if (p[4] == 'S') {
                        skip = 1;
                        ParseSKIP(5);
                        continue;
                    }
                }
                if (p[2] == 'O' && p[3] == 'F' && p[4] == 'S') {
                    bytes += 9;
                    p += 9;
                    continue;
                }
                ParseSKIP(11);
                continue;
            }
            if (p[1] == 'S' && p[2] == 'V' && p[3] == 'T' && p[4] == '[') {
                const char *end = strstr(p, "]#");
                if (end) {
                    const char *option;
                    switch (g_Save.chosenServantId) {
                    case CHARA_SABER:
                        option = p + 5;
                        break;
                    case CHARA_ARCHER:
                        option = strstr(p, "][") + 2;
                        break;
                    case CHARA_CASTER:
                        option = strstr(p, "][") + 2;
                        option = strstr(option, "][") + 2;
                        break;
                    default:
                        option = strstr(p, "][") + 2;
                        option = strstr(option, "][") + 2;
                        option = strstr(option, "][") + 2;
                        break;
                    }
                    for (;;) {
                        if (SJIS(*option)) {
                            bytes++;
                            option++;
                        } else if (*option == ']')
                            break;
                        count++;
                        bytes++;
                        option++;
                        GROW(curWidth);
                        WAIT(curDelay);
                    }
                    {
                        int skipped = end + 2 - p;
                        p += skipped;
                    }
                } else {
                    p += 2;
                }
            } else if (p[1] == 'S' && p[2] == 'V' && p[3] == 'T') {
                const char *name = (const char *)CharaId_GetClassName(g_Save.chosenServantId);
                if (name) {
                    int amount = strlen(name);
                    count += amount;
                    bytes += amount;
                    p += 4;
                    GROW(amount * curWidth);
                    WAIT(amount * curDelay);
                    continue;
                }
            } else if (p[1] == 'S' && p[2] == 'P') {
                count++;
                p += 5;
                bytes += 5;
                GROW(curWidth);
                WAIT(curDelay);
                continue;
            } else if (p[1] == 'S' && p[2] == 'K') {
                char num[4];
                const char *name;
                num[0] = p[3];
                num[1] = p[4];
                num[2] = p[5];
                num[3] = 0;
                name = ChaData_Text0(atoi(num));
                if (name) {
                    int amount = strlen(name);
                    count += amount;
                    bytes += amount;
                    p += 6;
                    GROW(amount * curWidth);
                    WAIT(amount * curDelay);
                    continue;
                }
            } else if (p[1] == 'S') {
                switch (p[2]) {
                case '1':
                    curWidth = (int)(charWidth * 0.25f);
                    ParseSKIP(3);
                    continue;
                case '2':
                    curWidth = (int)(charWidth * 0.5f);
                    ParseSKIP(3);
                    continue;
                case '3':
                    curWidth = (int)(charWidth * 0.75f);
                    ParseSKIP(3);
                    continue;
                case '4':
                    curWidth = charWidth;
                    ParseSKIP(3);
                    continue;
                case '5':
                    curWidth = (int)(charWidth * 1.25f);
                    ParseSKIP(3);
                    continue;
                case '6':
                    curWidth = (int)(charWidth * 1.5f);
                    ParseSKIP(3);
                    continue;
                case '7':
                    curWidth = (int)(charWidth * 2.0f);
                    ParseSKIP(3);
                    continue;
                }
            } else if (p[1] == 'T' && p[2] == 'V' && p[3] == 'A' && p[4] == 'L') {
                char num[32];
                int amount;
                num[0] = p[5];
                num[1] = p[6];
                num[2] = 0;
                sprintf(num, "%d", g_TextNumberVars[atoi(num)]);
                amount = strlen(num);
                bytes += amount;
                count += amount;
                p += 7;
                GROW(amount * curWidth);
                WAIT(amount * curDelay);
                continue;
            } else if (p[1] == 'T' && p[2] == 'I' && p[3] == 'T' && p[4] == 'M') {
                char num[4];
                int kind;
                const char *name;
                num[0] = p[5];
                num[1] = p[6];
                num[2] = 0;
                kind = g_TextNumberVars[atoi(num)];
                num[0] = p[7];
                num[1] = p[8];
                num[2] = 0;
                name = ItemParam_FindData(kind, g_TextNumberVars[atoi(num)]);
#ifdef CCC_PORT
                name = English_Follow(name);
#endif
                if (name) {
                    int amount = strlen(name);
                    GROW(amount * curWidth);
                    count += amount;
                    bytes += amount;
                    column += amount;
                    WAIT(amount * curDelay);
                    GROW(amount * curWidth);
                }
                p += 9;
                continue;
            } else if (p[1] == 'T' && p[2] == 'R' && p[3] == 'G') {
                p += 5;
                bytes += 5;
                count++;
                GROW(curWidth);
                WAIT(curDelay);
                continue;
            } else if (p[1] == 'T') {
                switch (p[2]) {
                case '1':
                    curDelay = (int)(charDelay * 5.0f);
                    ParseSKIP(3);
                    continue;
                case '2':
                    curDelay = (int)(charDelay * 1.5f);
                    ParseSKIP(3);
                    continue;
                case '3':
                    curDelay = (int)(charDelay * 1.25f);
                    ParseSKIP(3);
                    continue;
                case '4':
                    curDelay = charDelay;
                    ParseSKIP(3);
                    continue;
                case '5':
                    curDelay = (int)(charDelay * 0.75f);
                    ParseSKIP(3);
                    continue;
                case '6':
                    curDelay = (int)(charDelay * 0.5f);
                    ParseSKIP(3);
                    continue;
                case '7':
                    curDelay = (int)(charDelay * 0.25f);
                    ParseSKIP(3);
                    continue;
                }
            } else if (p[1] == 'I' && p[2] == 'T' && p[3] == 'E' && p[4] == 'M') {
                char num[4];
                int kind;
                const char *name;
                num[0] = p[5];
                num[1] = p[6];
                num[2] = p[7];
                num[3] = 0;
                kind = atoi(num);
                num[0] = p[8];
                num[1] = 0;
                name = ItemParam_FindData(kind, atoi(num));
#ifdef CCC_PORT
                name = English_Follow(name);
#endif
                if (name) {
                    int amount = strlen(name);
                    GROW(amount * curWidth);
                    count += amount;
                    bytes += amount;
                    column += amount;
                    WAIT(amount * curDelay);
                }
                p += 9;
                continue;
            } else if (p[1] == 'F' && p[2] == 'A' && p[3] == 'M' && p[4] == 'I' && p[5] == 'L' && p[6] == 'Y') {
                int amount = strlen(g_Save.familyName);
                count += amount >> NAME_SHIFT;
                bytes += amount;
                p += 7;
                GROW(curWidth * (amount >> NAME_SHIFT));
                WAIT(curDelay * (amount >> NAME_SHIFT));
                continue;
            } else if (p[1] == 'G') {
                if (p[2] == 'I' && p[3] == 'V' && p[4] == 'E' && p[5] == 'N') {
                    int amount = strlen(g_Save.givenName);
                    count += amount >> NAME_SHIFT;
                    bytes += amount;
                    p += 6;
                    GROW(curWidth * (amount >> NAME_SHIFT));
                    WAIT(curDelay * (amount >> NAME_SHIFT));
                    continue;
                }
            } else if (p[1] == 'N') {
                if (p[2] == 'I' && p[3] == 'C' && p[4] == 'K') {
                    int amount = strlen(g_Save.nickName);
                    count += amount >> NAME_SHIFT;
                    bytes += amount;
                    p += 5;
                    GROW(curWidth * (amount >> NAME_SHIFT));
                    WAIT(curDelay * (amount >> NAME_SHIFT));
                    continue;
                }
            } else if (p[1] == 'V' && p[2] == 'A' && p[3] == 'L') {
                char num[32];
                int amount;
                num[0] = p[4];
                num[1] = p[5];
                num[2] = p[6];
                num[3] = 0;
                sprintf(num, "%d", VARS[atoi(num)]);
                amount = strlen(num);
                bytes += amount;
                count += amount;
                p += 7;
                GROW(amount * curWidth);
                WAIT(amount * curDelay);
                continue;
            } else if (p[1] == 'F' && p[2] == 'L' && p[3] == 'G') {
                char num[32];
                num[0] = p[4];
                num[1] = p[5];
                num[2] = p[6];
                num[3] = p[7];
                num[4] = 0;
                sprintf(num, "%d", Flag_Get(atoi(num)));
                bytes += strlen(num);
                p += 8;
                GROW(curWidth);
                WAIT(curDelay);
                continue;
            } else if (p[1] == '[') {
                const char *end = strstr(p, "]#");
                if (end) {
                    const char *option;
                    if (g_Save.playerProfile == 0)
                        option = p + 2;
                    else
                        option = strstr(p, "][") + 2;
                    for (;;) {
                        if (SJIS(*option)) {
                            bytes++;
                            option++;
                        } else if (*option == ']')
                            break;
                        count++;
                        bytes++;
                        option++;
                        GROW(curWidth);
                        WAIT(curDelay);
                    }
                    {
                        int skipped = end + 2 - p;
                        p += skipped;
                    }
                    continue;
                }
                p += 2;
                continue;
            }
            bytes++;
            if (skip) {
                p++;
                continue;
            }
            GROW(10);
            count++;
            column++;
            WAIT(curDelay);
            break;
        case '\n':
        case '\r':
            bytes++;
            if (line == maxLine) {
                if (lines)
                    *lines = line;
                if (length)
                    *length = bytes;
                return count;
            }
            if (maxLine != -1)
                count = 0;
            column = 0;
            if (width)
                *width = 0;
            line++;
            if (p[1] == 0xD) {
                bytes++;
                p++;
            }
            break;
        case ' ':
            bytes++;
            if (skip) {
                p++;
                continue;
            }
            GROW(space);
            count++;
            column++;
            WAIT(curDelay);
            break;
        default:
            bytes++;
            if (skip) {
                p++;
                continue;
            }
            GROW(space);
            count++;
            column++;
            WAIT(curDelay);
            break;
        }
        p++;
    }
    line++;
    if (lines)
        *lines = line;
    if (length)
        *length = bytes;
    return count;
}

#define WAIT_ROW(digit, factor)                                                                                        \
    case digit:                                                                                                        \
        wait = (int)(charDelay * factor);                                                                              \
        p += 3;                                                                                                        \
        continue;

int Text_DrawFormatted(float x, float y, float scaleX, float scaleY, int charWidth, int charHeight, int fadeSpan,
    int charDelay, int time, int wrap, const char *str, int align, int color, int blend, unsigned int image, int layer,
    int priority, Addr font, Addr rubyFont)
{
    int skip = 0;
#ifdef CCC_PORT
    str = English_Follow(str);
#endif
    if (str) {
        struct GfxTextCmd *cmd = (struct GfxTextCmd *)GfxCmd_New(0x58);
        if (cmd) {
            int len;
            char buf[4];
            const char *p;
            GfxCmd_Push((GfxCmd *)cmd, layer, priority);
            cmd->type = 4;
            cmd->x = (float)(int)x;
            cmd->y = (float)(int)y;
            cmd->scaleX = scaleX;
            cmd->scaleY = scaleY;
            cmd->align = align;
            cmd->blend = blend;
            cmd->image = image;
            cmd->wrap = wrap;
            cmd->fadeSpan = fadeSpan;
            cmd->charDelay = charDelay;
            cmd->time = time;
            cmd->color = color;
            cmd->font = (Font *)font;
            cmd->rubyFont = (Font *)rubyFont;
            if (charWidth == -1)
                cmd->charWidth = 0x10;
            else
                cmd->charWidth = charWidth;
            if (charHeight == -1)
                cmd->charHeight = 0x18;
            else
                cmd->charHeight = charHeight;
            cmd->glyphCount = Text_Parse(str, cmd->charWidth, cmd->charHeight, wrap, -1, 0, 0, 0, 0, &len, 10);
            cmd->text = Text_Expand(str, 0, len + 1);
            cmd->vertices = sceGuGetMemory(cmd->glyphCount * 0x60);
            cmd->charTimes = (int *)GfxCmd_New(cmd->glyphCount * 4);
            p = cmd->text;
            {
                int curColor = color;
                int unused = cmd->glyphCount;
                int i = 0;
                float alphaRate = (float)(unsigned int)((color >> 24) & 0xFF) / 255.0f;
                int curAlpha = (color >> 24) & 0xFF;
                int count = 0;
                int span = fadeSpan;
                int wait = charDelay;
                int charTime = 0;
                for (i = 0; i < cmd->glyphCount * 4;) {
                    char c;
                    if (time != -1) {
                        curAlpha = (time - charTime) * 255 / span;
                        cmd->charTimes[count] = charTime;
                        if (time >= charTime + span)
                            curAlpha = 255;
                        else if (curAlpha < 0)
                            break;
                    }
                    c = *p;
                    if (((unsigned char)c >= 0x81 && (unsigned char)c < 0xA0) ||
                        ((unsigned char)c >= 0xE0 && (unsigned char)c < 0xFD)) {
                        if (skip) {
                            p += 2;
                            continue;
                        }
                        p += 2;
                    } else {
                        switch (c) {
                        case '#':
                            if (p[1] == 'C') {
                                if (p[2] == 'D' && p[3] == 'E' && p[4] == 'F') {
                                    curColor = color;
                                    p += 5;
                                    continue;
                                }
                                if (!(cmd->align & 0x20)) {
                                    int red, green, blue;
                                    buf[0] = p[2];
                                    buf[1] = p[3];
                                    buf[2] = p[4];
                                    buf[3] = 0;
                                    red = atoi(buf) & 0xFF;
                                    buf[0] = p[5];
                                    buf[1] = p[6];
                                    buf[2] = p[7];
                                    buf[3] = 0;
                                    green = atoi(buf) & 0xFF;
                                    buf[0] = p[8];
                                    buf[1] = p[9];
                                    buf[2] = p[10];
                                    buf[3] = 0;
                                    blue = atoi(buf) & 0xFF;
                                    if (color != (int)(((color >> 24) & 0xFF) << 24))
                                        curColor = 0xFF000000 | blue << 16 | green << 8 | red;
                                }
                                p += 11;
                                continue;
                            }
                            if (p[1] == 'R') {
                                if (p[2] == 'E' && p[3] == 'N' && p[4] == 'D') {
                                    p += 5;
                                    continue;
                                }
                                if (p[2] == 'U' && p[3] == 'B') {
                                    if (p[4] == 'E') {
                                        skip = 0;
                                        p += 5;
                                        continue;
                                    }
                                    if (p[4] == 'S') {
                                        p += 5;
                                        skip = 1;
                                        continue;
                                    }
                                }
                                if (p[2] == 'O' && p[3] == 'F' && p[4] == 'S') {
                                    p += 9;
                                    continue;
                                }
                                p += 11;
                                continue;
                            }
                            if (p[1] == 'S' && p[2] == 'P') {
                                p += 5;
                                if (skip)
                                    continue;
                                break;
                            }
                            if (p[1] == 'S') {
                                switch (p[2]) {
                                case '1':
                                case '2':
                                case '3':
                                case '4':
                                case '5':
                                case '6':
                                case '7':
                                    p += 3;
                                    continue;
                                }
                            } else if (p[1] == 'T') {
                                switch (p[2]) {
                                    WAIT_ROW('1', 5.0f)
                                    WAIT_ROW('2', 1.5f)
                                    WAIT_ROW('3', 1.25f)
                                case '4':
                                    wait = charDelay;
                                    p += 3;
                                    continue;
                                    WAIT_ROW('5', 0.75f)
                                    WAIT_ROW('6', 0.5f)
                                    WAIT_ROW('7', 0.25f)
                                }
                            }
                            p++;
                            if (skip)
                                continue;
                            break;
                        case '\n':
                        case '\r':
                        case ' ':
                            if (p[1] == 0xD)
                                p++;
                            p++;
                            continue;
                        default:
                            p++;
                            if (skip)
                                continue;
                            break;
                        }
                    }
                    {
                        unsigned int shown = ((int)(curAlpha * alphaRate) & 0xFF) << 24 |
                                             (curColor >> 16 & 0xFF) << 16 | (curColor >> 8 & 0xFF) << 8 |
                                             (curColor & 0xFF);
                        cmd->vertices[i].color = shown;
                        cmd->vertices[i + 1].color = shown;
                        cmd->vertices[i + 2].color = shown;
                        cmd->vertices[i + 3].color = shown;
                    }
                    charTime += wait;
                    i += 4;
                    count++;
                }
                cmd->glyphCount = count;
            }
            return 1;
        }
    }
    return 0;
}

#undef WAIT_ROW

#undef WAIT_ROW

typedef struct Font {
    int w, h;
} Font;

static inline void SetCorner(TexColorVertex &vertex, float cornerX, float cornerY, float x, float y)
{
    vertex.x = cornerX;
    vertex.y = cornerY;
    vertex.z = 0.0f;
    vertex.x += x;
    vertex.y += y;
}

int Text_DrawFontGlyphs(GfxTextCmd *gfxTextCmd, Font *font, int perRow, int unused, int perPage, const char *str,
    const char *end, int baseCount, float x, float y, int first, int width)
{
    int offset = 0;
    int count = 0;
    int charIndex = g_TextCharIndex;
    const char *cursor;
    int step;
    float rate, glyphPos;
    for (cursor = str; cursor <= end;) {
        int c = (unsigned char)*cursor;
        if ((c > 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0xFD))
            cursor += 2;
        else
            cursor += 1;
        count++;
    }
    rate = (float)baseCount / (float)count;
    step = (width / count + width - 8) / count;
    if (step < 8)
        step = BY_LANGUAGE(8, English_GetSmallStep());
    if ((gfxTextCmd->align & 0x80) && baseCount < 4) {
        int span = (count - 1) * step + 8;
        offset = width / 2 - span / 2;
    }
    glyphPos = (float)first;
    y += 2.0f;
    x += (float)(charIndex + offset);
    for (cursor = str; cursor <= end;) {
        int glyph = (int)glyphPos;
        int time, color, c, high, alpha, maxAlpha, glyphIndex;
        short code;
        if (glyph >= gfxTextCmd->glyphCount)
            break;
        time = gfxTextCmd->time;
        c = (unsigned char)*cursor;
        maxAlpha = gfxTextCmd->color >> 24 & 0xFF;
        high = c << 8;
        if (time != -1) {
            int startTime = gfxTextCmd->charTimes[glyph];
            alpha = (gfxTextCmd->time - startTime) * 255 / gfxTextCmd->fadeSpan;
            if (gfxTextCmd->time >= startTime + gfxTextCmd->fadeSpan)
                alpha = 255;
        } else
            alpha = 255;
        if (maxAlpha < alpha)
            alpha = maxAlpha;
        if ((c > 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0xFD)) {
            code = (high | (unsigned char)cursor[1]);
            cursor += 2;
        } else {
            code = high;
            cursor += 1;
        }
        glyphIndex = GlyphMap_FindIndex(font, code);
        if (glyphIndex != -1) {
            unsigned int color;
            int index, col, row, u, v;
            TexColorVertex *vertex = sceGuGetMemory(4 * sizeof(TexColorVertex));
            if (!vertex)
                break;
            Gfx_UseTexture(((gfxTextCmd->image >> 16) + 1) << 16 | glyphIndex / perPage);
            index = glyphIndex % perPage;
            col = index % perRow;
            row = index / perRow;
            u = col * font->w;
            v = row * font->h;
            SetCorner(vertex[0], 0.0f, 0.0f, x, y);
            SetCorner(vertex[1], 8.0f, 0.0f, x, y);
            SetCorner(vertex[2], 0.0f, 8.0f, x, y);
            SetCorner(vertex[3], 8.0f, 8.0f, x, y);
            color = alpha << 24 | (g_TextTagColor >> 16 & 0xFF) << 16 | (g_TextTagColor >> 8 & 0xFF) << 8 |
                    (g_TextTagColor & 0xFF);
            vertex[0].color = vertex[1].color = vertex[2].color = vertex[3].color = color;
            vertex[0].u = (float)u;
            vertex[0].v = (float)v;
            vertex[1].u = (float)(u + font->w - 1);
            vertex[1].v = (float)v;
            vertex[2].u = (float)u;
            vertex[2].v = (float)(v + font->h - 1);
            vertex[3].u = (float)(u + font->w - 1);
            vertex[3].v = (float)(v + font->h - 1);
            sceKernelDcacheWritebackRange(vertex, 4 * sizeof(TexColorVertex));
            sceGuDrawArray(4, (void *)0x80019F, 4, 0, vertex);
        }
        x += (float)step;
        glyphPos += rate;
    }
    return 1;
}

struct DrawGlyphsFont {
    int w, h;
};

#define DrawGlyphsSJIS(c) (((c) >= 0x81 && (c) < 0xA0) || ((c) >= 0xE0 && (c) < 0xFD))
#define LETTER BY_LANGUAGE(10, ENGLISH_LETTER)
// English letters use the whole height of their cell.
#define LOWEST_ROW BY_LANGUAGE(1.0f, 0.0f)
#define CENTER(line)                                                                                                   \
    if (cmd->align & 2) {                                                                                              \
        Text_Parse(cmd->text, cmd->charWidth, cmd->charHeight, cmd->wrap, line, &width, 0, 0, 0, 0, LETTER);           \
        width >>= 1;                                                                                                   \
        x -= (float)width;                                                                                             \
    }
#define SIZE(k)                                                                                                        \
    charWidth = (int)((float)baseWidth * k);                                                                           \
    charHeight = (int)((float)baseHeight * k)

int Text_DrawGlyphs(GfxTextCmd *cmd)
{
    const char *ruby = 0;
    float rubyX = 0.0f, rubyY = 0.0f;
    struct TexRef *image;
    struct TexBankEntry *bankEntry;
    struct DrawGlyphsFont *font, *rubyFont;
    const char *p;
    int line;
    int baseWidth, baseHeight;
    int normalWidth, normalHeight, charWidth, charHeight, columns, perPage, rubyColumns, rubyRows, rubyPerPage;
    int bank;
    int width, lines;
    float x, y;
    int icon, column, drawn, i;
    g_TextTagColor = g_TextDefaultColor;
    image = TexBank_GetImage(cmd->image);
    bankEntry = TexBank_Get(cmd->image >> 16);
    if (!bankEntry || !image)
        return 0;
    Gfx_BindTexture(image, cmd->blend, -1);
    p = cmd->text;
    line = 0;
    bank = cmd->image >> 16;
    if (bank == 0) {
        font = (DrawGlyphsFont *)&g_GlyphMap0;
        columns = image->width / font->w;
        perPage = image->height / font->h * columns;
        baseWidth = (int)((float)(font->w - 1) * cmd->scaleX);
        baseHeight = (int)((float)(font->h >> 1) * cmd->scaleY);
    } else {
        font = (DrawGlyphsFont *)cmd->font;
        if (!font)
            font = (DrawGlyphsFont *)&g_GlyphMap1;
        columns = image->width / font->w;
        perPage = image->height / font->h * columns;
        baseWidth = (int)((float)(font->w - 1) * cmd->scaleX);
        baseHeight = (int)((float)(font->h >> 1) * cmd->scaleY);
    }
    charWidth = baseWidth;
    charHeight = baseHeight;
    rubyFont = (DrawGlyphsFont *)cmd->rubyFont;
    if (!rubyFont)
        rubyFont = (DrawGlyphsFont *)&g_GlyphMap2;
    image = TexBank_GetImage((bank + 1) << 16);
    if (!image)
        return 0;
    rubyColumns = image->width / rubyFont->w;
    rubyRows = image->height / rubyFont->h;
    rubyPerPage = image->height / rubyFont->h * rubyColumns;
    y = cmd->y;
    if (cmd->align & 4) {
        Text_Parse(cmd->text, cmd->charWidth, cmd->charHeight, cmd->wrap, -1, 0, &lines, 0, 0, 0, 10);
        if (lines) {
            {
                int size = charHeight * 2;
                lines = lines * size;
            }
            y -= (float)(lines >> 1);
        }
    }
    x = cmd->x;
    CENTER(0)
    if (cmd->scaleX != 1.0f || cmd->scaleY != 1.0f)
        sceGuTexFilter(1, 1);
    g_TextCharIndex = 0;
    icon = -1;
    normalWidth = charWidth;
    normalHeight = charHeight;
    drawn = 0;
    column = 0;
    for (i = 0; *p;) {
        int draw = 1;
        switch (*p) {
        case '#':
            if (p[1] == 'C') {
                if (p[2] == 'D' && p[3] == 'E' && p[4] == 'F')
                    p += 5;
                else
                    p += 11;
                draw = 0;
            } else if (p[1] == 'R') {
                if (p[2] == 'E' && p[3] == 'N' && p[4] == 'D') {
                    p += 5;
                    draw = 0;
                } else if (p[2] == 'U' && p[3] == 'B' && p[4] == 'E') {
                    const char *scan = p + 5;
                    const char *next = p + 5;
                    int baseCount = 0;
                    int span = 0;
                    int unit = BY_LANGUAGE(charWidth, ENGLISH_LETTER);
                    while (scan && *scan) {
                        switch (*scan) {
                        case '#':
                            if (scan[1] == 'C') {
                                if (scan[2] == 'D' && scan[3] == 'E' && scan[4] == 'F') {
                                    scan += 5;
                                    continue;
                                }
                                scan += 11;
                                continue;
                            }
                            if (scan[1] == 'R') {
                                if (scan[2] == 'E' && scan[3] == 'N' && scan[4] == 'D') {
                                    scan = 0;
                                    continue;
                                }
                                if (scan[2] == 'U' && scan[3] == 'B') {
                                    if (scan[4] == 'E') {
                                        scan += 5;
                                        continue;
                                    }
                                    if (scan[4] == 'S') {
                                        scan += 5;
                                        continue;
                                    }
                                }
                                scan += 11;
                                continue;
                            }
                            if (scan[1] == 'S') {
                                switch (scan[2]) {
                                case '1':
                                    unit = (int)((float)baseWidth * 0.25f);
                                    scan += 3;
                                    continue;
                                case '2':
                                    unit = (int)((float)baseWidth * 0.5f);
                                    scan += 3;
                                    continue;
                                case '3':
                                    unit = (int)((float)baseWidth * 0.75f);
                                    scan += 3;
                                    continue;
                                case '4':
                                    unit = normalWidth;
                                    scan += 3;
                                    continue;
                                case '5':
                                    unit = (int)((float)baseWidth * 1.25f);
                                    scan += 3;
                                    continue;
                                case '6':
                                    unit = (int)((float)baseWidth * 1.5f);
                                    scan += 3;
                                    continue;
                                case '7':
                                    unit = (int)((float)baseWidth * 2.0f);
                                    scan += 3;
                                    continue;
                                }
                            } else if (scan[1] == 'T') {
                                switch (scan[2]) {
                                case '1':
                                case '2':
                                case '3':
                                case '4':
                                case '5':
                                case '6':
                                case '7':
                                    scan += 3;
                                    continue;
                                }
                            }
                            break;
                        case '\r':
                        case '\n':
                            if (scan[1] == 0xD)
                                scan++;
                            scan++;
                            continue;
                        }
                        {
                            int c = (unsigned char)*scan;
                            if (DrawGlyphsSJIS(c)) {
                                scan += 2;
                                baseCount++;
                            } else {
                                baseCount++;
                                scan++;
                            }
                            span += unit;
                        }
                    }
                    if (!(cmd->align & 0x40))
                        Text_DrawFontGlyphs(cmd, (Font *)rubyFont, rubyColumns, rubyRows, rubyPerPage, ruby, p - 1,
                            baseCount, rubyX, rubyY - (float)charHeight - 10.0f, drawn, span);
                    p = next;
                    ruby = 0;
                    draw = 0;
                } else if (p[2] == 'U' && p[3] == 'B' && p[4] == 'S') {
                    rubyX = x;
                    rubyY = y;
                    p += 5;
                    ruby = p;
                    draw = 0;
                } else if (p[2] == 'O' && p[3] == 'F' && p[4] == 'S') {
                    char num[5];
                    num[0] = p[5];
                    num[1] = p[6];
                    num[2] = p[7];
                    num[3] = p[8];
                    num[4] = 0;
                    g_TextCharIndex = atoi(num);
                    p += 9;
                    draw = 0;
                } else {
                    if (!(cmd->align & 0x20)) {
                        char num[4];
                        int red, green, blue;
                        num[0] = p[2];
                        num[1] = p[3];
                        num[2] = p[4];
                        num[3] = 0;
                        red = atoi(num) & 0xFF;
                        num[0] = p[5];
                        num[1] = p[6];
                        num[2] = p[7];
                        num[3] = 0;
                        green = atoi(num) & 0xFF;
                        num[0] = p[8];
                        num[1] = p[9];
                        num[2] = p[10];
                        num[3] = 0;
                        blue = atoi(num) & 0xFF;
                        g_TextTagColor = 0xFF000000 | blue << 16 | green << 8 | red;
                    }
                    p += 11;
                    draw = 0;
                }
            } else if (p[1] == 'S' && p[2] == 'P') {
                char num[3];
                num[0] = p[3];
                num[1] = p[4];
                num[2] = 0;
                icon = atoi(num);
            } else if (p[1] == 'S') {
                switch (p[2]) {
                case '1':
                    SIZE(0.25f);
                    p += 3;
                    continue;
                case '2':
                    SIZE(0.5f);
                    p += 3;
                    continue;
                case '3':
                    SIZE(0.75f);
                    p += 3;
                    continue;
                case '4':
                    charWidth = normalWidth;
                    charHeight = normalHeight;
                    p += 3;
                    continue;
                case '5':
                    SIZE(1.25f);
                    p += 3;
                    continue;
                case '6':
                    SIZE(1.5f);
                    p += 3;
                    continue;
                case '7':
                    SIZE(2.0f);
                    p += 3;
                    continue;
                }
            } else if (p[1] == 'T') {
                switch (p[2]) {
                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                case '7':
                    p += 3;
                    continue;
                }
            }
            break;
        case '\n':
        case '\r':
            line++;
            y += (float)cmd->charHeight;
            x = cmd->x;
            CENTER(line)
            column = 0;
            if (p[1] == 0xD)
                p++;
            p++;
            draw = 0;
            break;
        case ' ':
            if (ruby) {
                p++;
                continue;
            }
            column++;
            if (cmd->align & 0x10)
                x += (float)LETTER;
            else
                x += (float)BY_LANGUAGE(cmd->charWidth, ENGLISH_LETTER);
            p++;
            draw = 0;
            break;
        }
        if (draw) {
            int code;
            if (ruby) {
                p++;
                continue;
            }
            if (icon != -1) {
                code = perPage * bankEntry->count + icon - columns * 2;
            } else {
                int c = (unsigned char)*p;
                code = c << 8;
                if (DrawGlyphsSJIS(c)) {
                    code |= (unsigned char)p[1];
                    code = GlyphMap_FindIndex((Font *)font, code);
                } else {
                    short code16 = code;
                    code = GlyphMap_FindIndex((Font *)font, code16);
                }
            }
            if (code != -1) {
                if (drawn >= cmd->glyphCount)
                    break;
                int page = code / perPage;
                if (Gfx_UseTexture(cmd->image >> 16 << 16 | page)) {
                    int cell = code % perPage;
                    int cellX = cell % columns;
                    int cellY = cell / columns;
                    int u = cellX * font->w;
                    int v = cellY * font->h;
                    cmd->vertices[i].x = 0.0f;
                    cmd->vertices[i].y = (float)-charHeight;
                    cmd->vertices[i].z = 0.0f;
                    cmd->vertices[i].x += x;
                    cmd->vertices[i].y += y;
                    cmd->vertices[i + 1].x = (float)charWidth;
                    cmd->vertices[i + 1].y = (float)-charHeight;
                    cmd->vertices[i + 1].z = 0.0f;
                    cmd->vertices[i + 1].x += x;
                    cmd->vertices[i + 1].y += y;
                    cmd->vertices[i + 2].x = 0.0f;
                    cmd->vertices[i + 2].y = (float)charHeight;
                    cmd->vertices[i + 2].y -= LOWEST_ROW;
                    cmd->vertices[i + 2].z = 0.0f;
                    cmd->vertices[i + 2].x += x;
                    cmd->vertices[i + 2].y += y;
                    cmd->vertices[i + 3].x = (float)charWidth;
                    cmd->vertices[i + 3].y = (float)charHeight;
                    cmd->vertices[i + 3].y -= LOWEST_ROW;
                    cmd->vertices[i + 3].z = 0.0f;
                    cmd->vertices[i + 3].x += x;
                    cmd->vertices[i + 3].y += y;
                    cmd->vertices[i].u = (float)u;
                    cmd->vertices[i].v = (float)v;
                    cmd->vertices[i + 1].u = (float)(u + font->w - 1);
                    cmd->vertices[i + 1].v = (float)v;
                    cmd->vertices[i + 2].u = (float)u;
                    cmd->vertices[i + 2].v = (float)(v + font->h - (int)LOWEST_ROW);
                    cmd->vertices[i + 3].u = (float)(u + font->w - 1);
                    cmd->vertices[i + 3].v = (float)(v + font->h - (int)LOWEST_ROW);
                    sceGuDrawArray(4, (void *)0x80019F, 4, 0, &cmd->vertices[i]);
                }
            }
            drawn++;
            if (icon != -1) {
                p += 5;
                icon = -1;
                x += (float)cmd->charWidth;
            } else {
                int c = (unsigned char)*p;
                if (DrawGlyphsSJIS(c)) {
                    x += (float)cmd->charWidth;
                    p += 2;
                } else {
                    p++;
                    {
                        int step = LETTER;
                        if (!(cmd->align & 0x10))
                            step = BY_LANGUAGE(cmd->charWidth, ENGLISH_LETTER);
                        x += (float)step;
                    }
                }
            }
            column++;
            i += 4;
        }
        if (cmd->wrap == column) {
            line++;
            y += (float)cmd->charHeight;
            x = cmd->x;
            column = 0;
            CENTER(line)
        }
    }
    if (cmd->scaleX != 1.0f || cmd->scaleY != 1.0f)
        sceGuTexFilter(0, 0);
    return 1;
}

unsigned int TextField_CalcHeight(Addr text, unsigned int wrap)
{
    unsigned int lines;

    if (text == 0) {
        return 0;
    }
    lines = 0;
#ifdef CCC_PORT
    if (Language_Get() == LANGUAGE_ENGLISH) {
        text = (Addr)English_Follow((const char *)text);
        wrap = 0x43;
    }
#endif
    Text_Parse((char *)text, 0xf, 0xf, wrap, 0xffffffff, 0, (int *)&lines, 0, 0, 0, 10);
    return lines;
}

char *TextBuf_Reserve(int size)
{
    size = (size + 3) & ~3;
    if (g_GfxCmdBufferUsed + size < g_GfxCmdBufferSize)
        return g_GfxCmdBuffer + g_GfxCmdBufferUsed;
    return 0;
}
