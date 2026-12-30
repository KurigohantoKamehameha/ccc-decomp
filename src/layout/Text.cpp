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

extern "C" {
extern int g_TextDefaultColor;
extern char s_RUBS[1];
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

int Text_Measure(const char *str, int a, int maxLine)
{
    int result = 0;
    int len;
    if (!str)
        return 0;
    len = Text_Parse(str, -1, -1, -1, -1, 0, 0, 0, 0, &len, 10);
    str = Text_Expand(str, TextBuf_Reserve(len + 1), len + 1);
    Text_Parse(str, a, -1, -1, maxLine, &result, 0, 0, 0, 0, 10);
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

bool Text_HasRuby(char *param_1)
{
    char *pcVar1;

    if (param_1 == 0x0) {
        return false;
    }
    pcVar1 = strstr(param_1, s_RUBS);
    return pcVar1 != 0x0;
}

void Text_CopyBytes(char *d, const char *s, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        *d = *s;
        d++;
        s++;
    }
}

void Text_SetNumberVar(int i, int v)
{
    g_TextNumberVars[i] = v;
}

int Text_GetNumberVar(int i)
{
    return g_TextNumberVars[i];
}

int Text_Draw(float x, float y, float scaleX, float scaleY, int w, int h, const char *str, int align,
    unsigned int color, int blend, unsigned int f1C, int a7, int s5, int font, int rubyFont)
{
    if (str) {
        struct GfxTextCmd *cmd = (GfxTextCmd *)GfxCmd_New(0x58);
        if (cmd) {
            int len;
            int i;
            GfxCmd_Push((GfxCmd *)cmd, a7, s5);
            cmd->type = 4;
            cmd->scaleX = scaleX;
            cmd->scaleY = scaleY;
            cmd->x = (float)(int)x;
            cmd->y = (float)(int)y;
            cmd->align = align;
            cmd->blend = blend;
            cmd->image = f1C;
            cmd->wrap = -1;
            cmd->fadeSpan = 0;
            cmd->charDelay = 0;
            cmd->time = -1;
            cmd->color = color;
            cmd->charTimes = 0;
            cmd->font = (Font *)font;
            cmd->rubyFont = (Font *)rubyFont;
            if (w == -1)
                cmd->charWidth = 0x10;
            else
                cmd->charWidth = w;
            if (h == -1)
                cmd->charHeight = 0x18;
            else
                cmd->charHeight = h;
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

int Text_DrawTwoColor(float x, float y, float scaleX, float scaleY, int w, int h, const char *str, int align,
    unsigned int col1, unsigned int col2, int blend, unsigned int f1C, int s7, int s6, int font, int rubyFont)
{
    struct GfxTextCmd *cmd = (GfxTextCmd *)GfxCmd_New(0x58);
    if (cmd) {
        int len;
        int i;
        GfxCmd_Push((GfxCmd *)cmd, s7, s6);
        cmd->type = 4;
        {
            cmd->x = (float)(int)x;
            cmd->y = (float)(int)y;
            cmd->scaleX = scaleX;
            cmd->scaleY = scaleY;
            cmd->blend = blend;
            cmd->image = f1C;
        }
        cmd->align = align;
        cmd->wrap = -1;
        cmd->fadeSpan = 0;
        cmd->charDelay = 0;
        cmd->time = -1;
        cmd->color = col1;
        cmd->charTimes = 0;
        cmd->font = (Font *)font;
        cmd->rubyFont = (Font *)rubyFont;
        if (w == -1)
            cmd->charWidth = 0x10;
        else
            cmd->charWidth = w;
        if (h == -1)
            cmd->charHeight = 0x18;
        else
            cmd->charHeight = h;
        cmd->glyphCount = Text_Parse(str, 0x10, 0x18, -1, -1, 0, 0, 0, 0, &len, 10);
        cmd->text = Text_Expand(str, 0, len + 1);
        cmd->vertices = sceGuGetMemory(cmd->glyphCount * 0x60);
        for (i = 0; i < cmd->glyphCount * 4; i += 4) {
            cmd->vertices[i].color = col1;
            cmd->vertices[i + 1].color = col1;
            cmd->vertices[i + 2].color = col2;
            cmd->vertices[i + 3].color = col2;
        }
        return 1;
    }
    return 0;
}

#define VARS ((int *)0x08B2924C)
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
                    const char *q;
                    switch (g_Save.chosenServantId) {
                    case CHARA_SABER:
                        q = p + 5;
                        break;
                    case CHARA_ARCHER:
                        q = strstr(p, "][") + 2;
                        break;
                    case CHARA_CASTER:
                        q = strstr(p, "][") + 2;
                        q = strstr(q, "][") + 2;
                        break;
                    default:
                        q = strstr(p, "][") + 2;
                        q = strstr(q, "][") + 2;
                        q = strstr(q, "][") + 2;
                        break;
                    }
                    for (;;) {
                        if (SJIS(*q)) {
                            *dst = *q;
                            q++;
                            dst++;
                        } else if (*q == ']')
                            break;
                        *dst = *q;
                        q++;
                        dst++;
                    }
                    {
                        int n = end + 2 - p;
                        p += n;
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
                    const char *q;
                    if (g_Save.playerProfile == 0)
                        q = p + 2;
                    else
                        q = strstr(p, "][") + 2;
                    for (;;) {
                        if (SJIS(*q)) {
                            *dst = *q;
                            q++;
                            dst++;
                        } else if (*q == ']')
                            break;
                        *dst = *q;
                        q++;
                        dst++;
                    }
                    {
                        int n = end + 2 - p;
                        p += n;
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
    n += k
#define GROW(k)                                                                                                        \
    if (width)                                                                                                         \
    *width += k
#define WAIT(k)                                                                                                        \
    if (time)                                                                                                          \
    *time += k

int Text_Parse(const char *src, int w, int h, int wrap, int maxLine, int *width, int *lines, int adv, int *time,
    int *length, int space)
{
    const char *p = src;
    int count = 0;
    int skip = 0;
    int line = 0;
    int n = 0;
    int col = 0;
    int cw = w;
    int ca;
    if (width)
        *width = 0;
    if (time)
        *time = 0;
    ca = adv;
    while (*p) {
        if (col == wrap) {
            if (line == maxLine) {
                if (lines)
                    *lines = line;
                if (length)
                    *length = n;
                return count;
            }
            if (maxLine != -1)
                count = 0;
            col = 0;
            if (width)
                *width = 0;
            line++;
        }
        if (SJIS(*p)) {
            if (skip) {
                n += 2;
                p += 2;
                continue;
            }
            GROW(cw);
            count++;
            col++;
            n += 2;
            WAIT(ca);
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
                    n += 9;
                    p += 9;
                    continue;
                }
                ParseSKIP(11);
                continue;
            }
            if (p[1] == 'S' && p[2] == 'V' && p[3] == 'T' && p[4] == '[') {
                const char *end = strstr(p, "]#");
                if (end) {
                    const char *q;
                    switch (g_Save.chosenServantId) {
                    case CHARA_SABER:
                        q = p + 5;
                        break;
                    case CHARA_ARCHER:
                        q = strstr(p, "][") + 2;
                        break;
                    case CHARA_CASTER:
                        q = strstr(p, "][") + 2;
                        q = strstr(q, "][") + 2;
                        break;
                    default:
                        q = strstr(p, "][") + 2;
                        q = strstr(q, "][") + 2;
                        q = strstr(q, "][") + 2;
                        break;
                    }
                    for (;;) {
                        if (SJIS(*q)) {
                            n++;
                            q++;
                        } else if (*q == ']')
                            break;
                        count++;
                        n++;
                        q++;
                        GROW(cw);
                        WAIT(ca);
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
                    n += amount;
                    p += 4;
                    GROW(amount * cw);
                    WAIT(amount * ca);
                    continue;
                }
            } else if (p[1] == 'S' && p[2] == 'P') {
                count++;
                p += 5;
                n += 5;
                GROW(cw);
                WAIT(ca);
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
                    n += amount;
                    p += 6;
                    GROW(amount * cw);
                    WAIT(amount * ca);
                    continue;
                }
            } else if (p[1] == 'S') {
                switch (p[2]) {
                case '1':
                    cw = (int)(w * 0.25f);
                    ParseSKIP(3);
                    continue;
                case '2':
                    cw = (int)(w * 0.5f);
                    ParseSKIP(3);
                    continue;
                case '3':
                    cw = (int)(w * 0.75f);
                    ParseSKIP(3);
                    continue;
                case '4':
                    cw = w;
                    ParseSKIP(3);
                    continue;
                case '5':
                    cw = (int)(w * 1.25f);
                    ParseSKIP(3);
                    continue;
                case '6':
                    cw = (int)(w * 1.5f);
                    ParseSKIP(3);
                    continue;
                case '7':
                    cw = (int)(w * 2.0f);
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
                n += amount;
                count += amount;
                p += 7;
                GROW(amount * cw);
                WAIT(amount * ca);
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
                if (name) {
                    int amount = strlen(name);
                    GROW(amount * cw);
                    count += amount;
                    n += amount;
                    col += amount;
                    WAIT(amount * ca);
                    GROW(amount * cw);
                }
                p += 9;
                continue;
            } else if (p[1] == 'T' && p[2] == 'R' && p[3] == 'G') {
                p += 5;
                n += 5;
                count++;
                GROW(cw);
                WAIT(ca);
                continue;
            } else if (p[1] == 'T') {
                switch (p[2]) {
                case '1':
                    ca = (int)(adv * 5.0f);
                    ParseSKIP(3);
                    continue;
                case '2':
                    ca = (int)(adv * 1.5f);
                    ParseSKIP(3);
                    continue;
                case '3':
                    ca = (int)(adv * 1.25f);
                    ParseSKIP(3);
                    continue;
                case '4':
                    ca = adv;
                    ParseSKIP(3);
                    continue;
                case '5':
                    ca = (int)(adv * 0.75f);
                    ParseSKIP(3);
                    continue;
                case '6':
                    ca = (int)(adv * 0.5f);
                    ParseSKIP(3);
                    continue;
                case '7':
                    ca = (int)(adv * 0.25f);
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
                if (name) {
                    int amount = strlen(name);
                    GROW(amount * cw);
                    count += amount;
                    n += amount;
                    col += amount;
                    WAIT(amount * ca);
                }
                p += 9;
                continue;
            } else if (p[1] == 'F' && p[2] == 'A' && p[3] == 'M' && p[4] == 'I' && p[5] == 'L' && p[6] == 'Y') {
                int amount = strlen(g_Save.familyName);
                count += amount >> 1;
                n += amount;
                p += 7;
                GROW(cw * (amount >> 1));
                WAIT(ca * (amount >> 1));
                continue;
            } else if (p[1] == 'G') {
                if (p[2] == 'I' && p[3] == 'V' && p[4] == 'E' && p[5] == 'N') {
                    int amount = strlen(g_Save.givenName);
                    count += amount >> 1;
                    n += amount;
                    p += 6;
                    GROW(cw * (amount >> 1));
                    WAIT(ca * (amount >> 1));
                    continue;
                }
            } else if (p[1] == 'N') {
                if (p[2] == 'I' && p[3] == 'C' && p[4] == 'K') {
                    int amount = strlen(g_Save.nickName);
                    count += amount >> 1;
                    n += amount;
                    p += 5;
                    GROW(cw * (amount >> 1));
                    WAIT(ca * (amount >> 1));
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
                n += amount;
                count += amount;
                p += 7;
                GROW(amount * cw);
                WAIT(amount * ca);
                continue;
            } else if (p[1] == 'F' && p[2] == 'L' && p[3] == 'G') {
                char num[32];
                num[0] = p[4];
                num[1] = p[5];
                num[2] = p[6];
                num[3] = p[7];
                num[4] = 0;
                sprintf(num, "%d", Flag_Get(atoi(num)));
                n += strlen(num);
                p += 8;
                GROW(cw);
                WAIT(ca);
                continue;
            } else if (p[1] == '[') {
                const char *end = strstr(p, "]#");
                if (end) {
                    const char *q;
                    if (g_Save.playerProfile == 0)
                        q = p + 2;
                    else
                        q = strstr(p, "][") + 2;
                    for (;;) {
                        if (SJIS(*q)) {
                            n++;
                            q++;
                        } else if (*q == ']')
                            break;
                        count++;
                        n++;
                        q++;
                        GROW(cw);
                        WAIT(ca);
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
            n++;
            if (skip) {
                p++;
                continue;
            }
            GROW(10);
            count++;
            col++;
            WAIT(ca);
            break;
        case '\n':
        case '\r':
            n++;
            if (line == maxLine) {
                if (lines)
                    *lines = line;
                if (length)
                    *length = n;
                return count;
            }
            if (maxLine != -1)
                count = 0;
            col = 0;
            if (width)
                *width = 0;
            line++;
            if (p[1] == 0xD) {
                n++;
                p++;
            }
            break;
        case ' ':
            n++;
            if (skip) {
                p++;
                continue;
            }
            GROW(space);
            count++;
            col++;
            WAIT(ca);
            break;
        default:
            n++;
            if (skip) {
                p++;
                continue;
            }
            GROW(space);
            count++;
            col++;
            WAIT(ca);
            break;
        }
        p++;
    }
    line++;
    if (lines)
        *lines = line;
    if (length)
        *length = n;
    return count;
}

#define WAIT_ROW(digit, factor)                                                                                        \
    case digit:                                                                                                        \
        wait = (int)(adv * factor);                                                                                    \
        p += 3;                                                                                                        \
        continue;

#define WAIT_ROW(digit, factor)                                                                                        \
    case digit:                                                                                                        \
        wait = (int)(adv * factor);                                                                                    \
        p += 3;                                                                                                        \
        continue;

int Text_DrawFormatted(float x, float y, float scaleX, float scaleY, int w, int h, int speed, int adv, int time,
    int f24, const char *str, int align, int color, int blend, unsigned int f1C, int a7, int s5, int font, int rubyFont)
{
    int skip = 0;
    if (str) {
        struct GfxTextCmd *cmd = (struct GfxTextCmd *)GfxCmd_New(0x58);
        if (cmd) {
            int len;
            char buf[4];
            const char *p;
            GfxCmd_Push((GfxCmd *)cmd, a7, s5);
            cmd->type = 4;
            cmd->x = (float)(int)x;
            cmd->y = (float)(int)y;
            cmd->scaleX = scaleX;
            cmd->scaleY = scaleY;
            cmd->align = align;
            cmd->blend = blend;
            cmd->image = f1C;
            cmd->wrap = f24;
            cmd->fadeSpan = speed;
            cmd->charDelay = adv;
            cmd->time = time;
            cmd->color = color;
            cmd->font = (Font *)font;
            cmd->rubyFont = (Font *)rubyFont;
            if (w == -1)
                cmd->charWidth = 0x10;
            else
                cmd->charWidth = w;
            if (h == -1)
                cmd->charHeight = 0x18;
            else
                cmd->charHeight = h;
            cmd->glyphCount = Text_Parse(str, cmd->charWidth, cmd->charHeight, f24, -1, 0, 0, 0, 0, &len, 10);
            cmd->text = Text_Expand(str, 0, len + 1);
            cmd->vertices = sceGuGetMemory(cmd->glyphCount * 0x60);
            cmd->charTimes = (int *)GfxCmd_New(cmd->glyphCount * 4);
            p = cmd->text;
            {
                int col = color;
                int n = cmd->glyphCount;
                int i = 0;
                float ratio = (float)(unsigned int)((color >> 24) & 0xFF) / 255.0f;
                int cur = (color >> 24) & 0xFF;
                int count = 0;
                int span = speed;
                int wait = adv;
                int at = 0;
                for (i = 0; i < cmd->glyphCount * 4;) {
                    char c;
                    if (time != -1) {
                        cur = (time - at) * 255 / span;
                        cmd->charTimes[count] = at;
                        if (time >= at + span)
                            cur = 255;
                        else if (cur < 0)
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
                                    col = color;
                                    p += 5;
                                    continue;
                                }
                                if (!(cmd->align & 0x20)) {
                                    int r, g, b;
                                    buf[0] = p[2];
                                    buf[1] = p[3];
                                    buf[2] = p[4];
                                    buf[3] = 0;
                                    r = atoi(buf) & 0xFF;
                                    buf[0] = p[5];
                                    buf[1] = p[6];
                                    buf[2] = p[7];
                                    buf[3] = 0;
                                    g = atoi(buf) & 0xFF;
                                    buf[0] = p[8];
                                    buf[1] = p[9];
                                    buf[2] = p[10];
                                    buf[3] = 0;
                                    b = atoi(buf) & 0xFF;
                                    if (color != (int)(((color >> 24) & 0xFF) << 24))
                                        col = 0xFF000000 | b << 16 | g << 8 | r;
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
                                    wait = adv;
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
                        unsigned int k = ((int)(cur * ratio) & 0xFF) << 24 | (col >> 16 & 0xFF) << 16 |
                                         (col >> 8 & 0xFF) << 8 | (col & 0xFF);
                        cmd->vertices[i].color = k;
                        cmd->vertices[i + 1].color = k;
                        cmd->vertices[i + 2].color = k;
                        cmd->vertices[i + 3].color = k;
                    }
                    at += wait;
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

static inline void SetCorner(TexColorVertex &vertex, float dx, float dy, float x, float y)
{
    vertex.x = dx;
    vertex.y = dy;
    vertex.z = 0.0f;
    vertex.x += x;
    vertex.y += y;
}

int Text_DrawFontGlyphs(GfxTextCmd *gfxTextCmd, Font *font, int perRow, int unused, int perPage, const char *str,
    const char *end, int n, float x, float y, int first, int width)
{
    int offset = 0;
    int count = 0;
    int base = g_TextCharIndex;
    const char *p;
    int step;
    float rate, pos;
    for (p = str; p <= end;) {
        int c = (unsigned char)*p;
        if ((c > 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0xFD))
            p += 2;
        else
            p += 1;
        count++;
    }
    rate = (float)n / (float)count;
    step = (width / count + width - 8) / count;
    if (step < 8)
        step = 8;
    if ((gfxTextCmd->align & 0x80) && n < 4) {
        int span = (count - 1) * step + 8;
        offset = width / 2 - span / 2;
    }
    pos = (float)first;
    y += 2.0f;
    x += (float)(base + offset);
    for (p = str; p <= end;) {
        int i = (int)pos;
        int time, color, c, high, a, alpha, g;
        short code;
        if (i >= gfxTextCmd->glyphCount)
            break;
        time = gfxTextCmd->time;
        c = (unsigned char)*p;
        alpha = gfxTextCmd->color >> 24 & 0xFF;
        high = c << 8;
        if (time != -1) {
            int t = gfxTextCmd->charTimes[i];
            a = (gfxTextCmd->time - t) * 255 / gfxTextCmd->fadeSpan;
            if (gfxTextCmd->time >= t + gfxTextCmd->fadeSpan)
                a = 255;
        } else
            a = 255;
        if (alpha < a)
            a = alpha;
        if ((c > 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0xFD)) {
            code = (high | (unsigned char)p[1]);
            p += 2;
        } else {
            code = high;
            p += 1;
        }
        g = GlyphMap_FindIndex(font, code);
        if (g != -1) {
            unsigned int color;
            int index, col, row, u, w;
            TexColorVertex *vertex = sceGuGetMemory(4 * sizeof(TexColorVertex));
            if (!vertex)
                break;
            Gfx_UseTexture(((gfxTextCmd->image >> 16) + 1) << 16 | g / perPage);
            index = g % perPage;
            col = index % perRow;
            row = index / perRow;
            u = col * font->w;
            w = row * font->h;
            SetCorner(vertex[0], 0.0f, 0.0f, x, y);
            SetCorner(vertex[1], 8.0f, 0.0f, x, y);
            SetCorner(vertex[2], 0.0f, 8.0f, x, y);
            SetCorner(vertex[3], 8.0f, 8.0f, x, y);
            color = a << 24 | (g_TextTagColor >> 16 & 0xFF) << 16 | (g_TextTagColor >> 8 & 0xFF) << 8 |
                    (g_TextTagColor & 0xFF);
            vertex[0].color = vertex[1].color = vertex[2].color = vertex[3].color = color;
            vertex[0].u = (float)u;
            vertex[0].v = (float)w;
            vertex[1].u = (float)(u + font->w - 1);
            vertex[1].v = (float)w;
            vertex[2].u = (float)u;
            vertex[2].v = (float)(w + font->h - 1);
            vertex[3].u = (float)(u + font->w - 1);
            vertex[3].v = (float)(w + font->h - 1);
            sceKernelDcacheWritebackRange(vertex, 4 * sizeof(TexColorVertex));
            sceGuDrawArray(4, (void *)0x80019F, 4, 0, vertex);
        }
        x += (float)step;
        pos += rate;
    }
    return 1;
}

struct DrawGlyphsFont {
    int w, h;
};

#define DrawGlyphsSJIS(c) (((c) >= 0x81 && (c) < 0xA0) || ((c) >= 0xE0 && (c) < 0xFD))
#define CENTER(line)                                                                                                   \
    if (o->align & 2) {                                                                                                \
        Text_Parse(o->text, o->charWidth, o->charHeight, o->wrap, line, &width, 0, 0, 0, 0, 10);                       \
        width >>= 1;                                                                                                   \
        x -= (float)width;                                                                                             \
    }
#define SIZE(k)                                                                                                        \
    cw = (int)((float)bw * k);                                                                                         \
    ch = (int)((float)bh * k)

int Text_DrawGlyphs(GfxTextCmd *o)
{
    const char *ruby = 0;
    float rx = 0.0f, ry = 0.0f;
    struct TexRef *img;
    struct TexBankEntry *tex;
    struct DrawGlyphsFont *font, *rfont;
    const char *p;
    int line;
    int bw, bh;
    int w, h, cw, ch, cols, total, rcols, rrows, rtotal;
    int bank;
    int width, lines;
    float x, y;
    int icon, col, drawn, i;
    g_TextTagColor = g_TextDefaultColor;
    img = TexBank_GetImage(o->image);
    tex = TexBank_Get(o->image >> 16);
    if (!tex || !img)
        return 0;
    Gfx_BindTexture(img, o->blend, -1);
    p = o->text;
    line = 0;
    bank = o->image >> 16;
    if (bank == 0) {
        font = (DrawGlyphsFont *)&g_GlyphMap0;
        cols = img->width / font->w;
        total = img->height / font->h * cols;
        bw = (int)((float)(font->w - 1) * o->scaleX);
        bh = (int)((float)(font->h >> 1) * o->scaleY);
    } else {
        font = (DrawGlyphsFont *)o->font;
        if (!font)
            font = (DrawGlyphsFont *)&g_GlyphMap1;
        cols = img->width / font->w;
        total = img->height / font->h * cols;
        bw = (int)((float)(font->w - 1) * o->scaleX);
        bh = (int)((float)(font->h >> 1) * o->scaleY);
    }
    cw = bw;
    ch = bh;
    rfont = (DrawGlyphsFont *)o->rubyFont;
    if (!rfont)
        rfont = (DrawGlyphsFont *)&g_GlyphMap2;
    img = TexBank_GetImage((bank + 1) << 16);
    if (!img)
        return 0;
    rcols = img->width / rfont->w;
    rrows = img->height / rfont->h;
    rtotal = img->height / rfont->h * rcols;
    y = o->y;
    if (o->align & 4) {
        Text_Parse(o->text, o->charWidth, o->charHeight, o->wrap, -1, 0, &lines, 0, 0, 0, 10);
        if (lines) {
            {
                int size = ch * 2;
                lines = lines * size;
            }
            y -= (float)(lines >> 1);
        }
    }
    x = o->x;
    CENTER(0)
    if (o->scaleX != 1.0f || o->scaleY != 1.0f)
        sceGuTexFilter(1, 1);
    g_TextCharIndex = 0;
    icon = -1;
    w = cw;
    h = ch;
    drawn = 0;
    col = 0;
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
                    const char *q = p + 5;
                    const char *next = p + 5;
                    int n = 0;
                    int span = 0;
                    int unit = cw;
                    while (q && *q) {
                        switch (*q) {
                        case '#':
                            if (q[1] == 'C') {
                                if (q[2] == 'D' && q[3] == 'E' && q[4] == 'F') {
                                    q += 5;
                                    continue;
                                }
                                q += 11;
                                continue;
                            }
                            if (q[1] == 'R') {
                                if (q[2] == 'E' && q[3] == 'N' && q[4] == 'D') {
                                    q = 0;
                                    continue;
                                }
                                if (q[2] == 'U' && q[3] == 'B') {
                                    if (q[4] == 'E') {
                                        q += 5;
                                        continue;
                                    }
                                    if (q[4] == 'S') {
                                        q += 5;
                                        continue;
                                    }
                                }
                                q += 11;
                                continue;
                            }
                            if (q[1] == 'S') {
                                switch (q[2]) {
                                case '1':
                                    unit = (int)((float)bw * 0.25f);
                                    q += 3;
                                    continue;
                                case '2':
                                    unit = (int)((float)bw * 0.5f);
                                    q += 3;
                                    continue;
                                case '3':
                                    unit = (int)((float)bw * 0.75f);
                                    q += 3;
                                    continue;
                                case '4':
                                    unit = w;
                                    q += 3;
                                    continue;
                                case '5':
                                    unit = (int)((float)bw * 1.25f);
                                    q += 3;
                                    continue;
                                case '6':
                                    unit = (int)((float)bw * 1.5f);
                                    q += 3;
                                    continue;
                                case '7':
                                    unit = (int)((float)bw * 2.0f);
                                    q += 3;
                                    continue;
                                }
                            } else if (q[1] == 'T') {
                                switch (q[2]) {
                                case '1':
                                case '2':
                                case '3':
                                case '4':
                                case '5':
                                case '6':
                                case '7':
                                    q += 3;
                                    continue;
                                }
                            }
                            break;
                        case '\r':
                        case '\n':
                            if (q[1] == 0xD)
                                q++;
                            q++;
                            continue;
                        }
                        {
                            int c = (unsigned char)*q;
                            if (DrawGlyphsSJIS(c)) {
                                q += 2;
                                n++;
                            } else {
                                n++;
                                q++;
                            }
                            span += unit;
                        }
                    }
                    if (!(o->align & 0x40))
                        Text_DrawFontGlyphs(o, (Font *)rfont, rcols, rrows, rtotal, ruby, p - 1, n, rx,
                            ry - (float)ch - 10.0f, drawn, span);
                    p = next;
                    ruby = 0;
                    draw = 0;
                } else if (p[2] == 'U' && p[3] == 'B' && p[4] == 'S') {
                    rx = x;
                    ry = y;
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
                    if (!(o->align & 0x20)) {
                        char num[4];
                        int r, g, b;
                        num[0] = p[2];
                        num[1] = p[3];
                        num[2] = p[4];
                        num[3] = 0;
                        r = atoi(num) & 0xFF;
                        num[0] = p[5];
                        num[1] = p[6];
                        num[2] = p[7];
                        num[3] = 0;
                        g = atoi(num) & 0xFF;
                        num[0] = p[8];
                        num[1] = p[9];
                        num[2] = p[10];
                        num[3] = 0;
                        b = atoi(num) & 0xFF;
                        g_TextTagColor = 0xFF000000 | b << 16 | g << 8 | r;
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
                    cw = w;
                    ch = h;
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
            y += (float)o->charHeight;
            x = o->x;
            CENTER(line)
            col = 0;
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
            col++;
            if (o->align & 0x10)
                x += 10.0f;
            else
                x += (float)o->charWidth;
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
                code = total * tex->count + icon - cols * 2;
            } else {
                int c = (unsigned char)*p;
                code = c << 8;
                if (DrawGlyphsSJIS(c)) {
                    code |= (unsigned char)p[1];
                    code = GlyphMap_FindIndex((Font *)font, code);
                } else {
                    short k = code;
                    code = GlyphMap_FindIndex((Font *)font, k);
                }
            }
            if (code != -1) {
                if (drawn >= o->glyphCount)
                    break;
                int page = code / total;
                if (Gfx_UseTexture(o->image >> 16 << 16 | page)) {
                    int cell = code % total;
                    int cx = cell % cols;
                    int cy = cell / cols;
                    int u = cx * font->w;
                    int v = cy * font->h;
                    o->vertices[i].x = 0.0f;
                    o->vertices[i].y = (float)-ch;
                    o->vertices[i].z = 0.0f;
                    o->vertices[i].x += x;
                    o->vertices[i].y += y;
                    o->vertices[i + 1].x = (float)cw;
                    o->vertices[i + 1].y = (float)-ch;
                    o->vertices[i + 1].z = 0.0f;
                    o->vertices[i + 1].x += x;
                    o->vertices[i + 1].y += y;
                    o->vertices[i + 2].x = 0.0f;
                    o->vertices[i + 2].y = (float)ch;
                    o->vertices[i + 2].y -= 1.0f;
                    o->vertices[i + 2].z = 0.0f;
                    o->vertices[i + 2].x += x;
                    o->vertices[i + 2].y += y;
                    o->vertices[i + 3].x = (float)cw;
                    o->vertices[i + 3].y = (float)ch;
                    o->vertices[i + 3].y -= 1.0f;
                    o->vertices[i + 3].z = 0.0f;
                    o->vertices[i + 3].x += x;
                    o->vertices[i + 3].y += y;
                    o->vertices[i].u = (float)u;
                    o->vertices[i].v = (float)v;
                    o->vertices[i + 1].u = (float)(u + font->w - 1);
                    o->vertices[i + 1].v = (float)v;
                    o->vertices[i + 2].u = (float)u;
                    o->vertices[i + 2].v = (float)(v + font->h - 1);
                    o->vertices[i + 3].u = (float)(u + font->w - 1);
                    o->vertices[i + 3].v = (float)(v + font->h - 1);
                    sceGuDrawArray(4, (void *)0x80019F, 4, 0, &o->vertices[i]);
                }
            }
            drawn++;
            if (icon != -1) {
                p += 5;
                icon = -1;
                x += (float)o->charWidth;
            } else {
                int c = (unsigned char)*p;
                if (DrawGlyphsSJIS(c)) {
                    x += (float)o->charWidth;
                    p += 2;
                } else {
                    p++;
                    {
                        int step = 10;
                        if (!(o->align & 0x10))
                            step = o->charWidth;
                        x += (float)step;
                    }
                }
            }
            col++;
            i += 4;
        }
        if (o->wrap == col) {
            line++;
            y += (float)o->charHeight;
            x = o->x;
            col = 0;
            CENTER(line)
        }
    }
    if (o->scaleX != 1.0f || o->scaleY != 1.0f)
        sceGuTexFilter(0, 0);
    return 1;
}

unsigned int TextField_CalcHeight(int src, unsigned int wrap)
{
    unsigned int local_10;

    if (src == 0) {
        return 0;
    }
    local_10 = 0;
    Text_Parse((char *)src, 0xf, 0xf, wrap, 0xffffffff, 0, (int *)&local_10, 0, 0, 0, 10);
    return local_10;
}

char *TextBuf_Reserve(int n)
{
    n = (n + 3) & ~3;
    if (g_GfxCmdBufferUsed + n < g_GfxCmdBufferSize)
        return g_GfxCmdBuffer + g_GfxCmdBufferUsed;
    return 0;
}
