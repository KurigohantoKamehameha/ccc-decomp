#include "game/tex_ref.h"
#include "game/gfx_vertex.h"
#include "game/tex_bank.h"
#include "game/gfx_cmds.h"
extern "C" {
struct Font {
    int w, h;
};

extern int g_TextCharIndex;
extern int D_08A29794;
extern int D_08A29798;
extern struct Font g_GlyphMap0;
extern struct Font g_GlyphMap1;
extern struct Font g_GlyphMap2;
struct TexRef *TexBank_GetImage(int);
struct TexBankEntry *TexBank_Get(int);
void Gfx_BindTexture(struct TexRef *, int, int);
int Text_Parse(const char *, int, int, int, int, int *, int *, int, int *, int *, int);
void sceGuTexFilter(int, int);
int Text_DrawFontGlyphs(
    struct GfxTextCmd *, struct Font *, int, int, int, const char *, const char *, int, float, float, int, int);
int atoi(const char *);
int GlyphMap_FindIndex(struct Font *, short);
void *Gfx_UseTexture(unsigned int);
void sceGuDrawArray(int, int, int, const void *, const void *);
#define SJIS(c) (((c) >= 0x81 && (c) < 0xA0) || ((c) >= 0xE0 && (c) < 0xFD))
#define CENTER(line)                                                                                                   \
    if (o->align & 2) {                                                                                                \
        Text_Parse(o->text, o->charWidth, o->charHeight, o->wrap, line, &width, 0, 0, 0, 0, 10);                       \
        width >>= 1;                                                                                                   \
        x -= (float)width;                                                                                             \
    }
#define SIZE(k)                                                                                                        \
    cw = (int)((float)bw * k);                                                                                         \
    ch = (int)((float)bh * k)

int Text_DrawGlyphs(struct GfxTextCmd *o)
{
    const char *ruby = 0;
    float rx = 0.0f, ry = 0.0f;
    struct TexRef *img;
    struct TexBankEntry *tex;
    struct Font *font, *rfont;
    const char *p;
    int line;
    int bw, bh;
    int w, h, cw, ch, cols, total, rcols, rrows, rtotal;
    int bank;
    int width, lines;
    float x, y;
    int icon, col, drawn, i;
    D_08A29798 = D_08A29794;
    img = TexBank_GetImage(o->image);
    tex = TexBank_Get(o->image >> 16);
    if (!tex || !img)
        return 0;
    Gfx_BindTexture(img, o->blend, -1);
    p = o->text;
    line = 0;
    bank = o->image >> 16;
    if (bank == 0) {
        font = &g_GlyphMap0;
        cols = img->width / font->w;
        total = img->height / font->h * cols;
        bw = (int)((float)(font->w - 1) * o->scaleX);
        bh = (int)((float)(font->h >> 1) * o->scaleY);
    } else {
        font = o->font;
        if (!font)
            font = &g_GlyphMap1;
        cols = img->width / font->w;
        total = img->height / font->h * cols;
        bw = (int)((float)(font->w - 1) * o->scaleX);
        bh = (int)((float)(font->h >> 1) * o->scaleY);
    }
    cw = bw;
    ch = bh;
    rfont = o->rubyFont;
    if (!rfont)
        rfont = &g_GlyphMap2;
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
                            if (SJIS(c)) {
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
                        Text_DrawFontGlyphs(
                            o, rfont, rcols, rrows, rtotal, ruby, p - 1, n, rx, ry - (float)ch - 10.0f, drawn, span);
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
                        D_08A29798 = 0xFF000000 | b << 16 | g << 8 | r;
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
                if (SJIS(c)) {
                    code |= (unsigned char)p[1];
                    code = GlyphMap_FindIndex(font, code);
                } else {
                    short k = code;
                    code = GlyphMap_FindIndex(font, k);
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
                    sceGuDrawArray(4, 0x80019F, 4, 0, &o->vertices[i]);
                }
            }
            drawn++;
            if (icon != -1) {
                p += 5;
                icon = -1;
                x += (float)o->charWidth;
            } else {
                int c = (unsigned char)*p;
                if (SJIS(c)) {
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
}
