#include "game/gfx_vertex.h"
#include "game/gfx_cmds.h"

typedef struct Font {
    int w, h;
} Font;

extern "C" {
extern int g_TextCharIndex;
extern int D_08A29798;
int GlyphMap_FindIndex(Font *, short);
TexColorVertex *sceGuGetMemory(int);
void Gfx_UseTexture(int);
void sceKernelDcacheWritebackRange(void *, int);
void sceGuDrawArray(int, int, int, void *, void *);
}

extern "C" int Text_DrawFontGlyphs(GfxTextCmd *gfxTextCmd, Font *font, int perRow, int unused, int perPage, const char *str, const char *end, int n, int first, int width, float x, float y)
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
    if ((gfxTextCmd->align & 0x80) && n < 4)
        offset = width / 2 - ((count - 1) * step + 8) / 2;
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
            TexColorVertex *v = sceGuGetMemory(4 * sizeof(TexColorVertex));
            if (!v)
                break;
            Gfx_UseTexture(((gfxTextCmd->image >> 16) + 1) << 16 | g / perPage);
            index = g % perPage;
            col = index % perRow;
            row = index / perRow;
            u = col * font->w;
            w = row * font->h;
            v[0].x = 0.0f;
            v[0].y = 0.0f;
            v[0].z = 0.0f;
            v[0].x += x;
            v[0].y += y;
            v[1].x = 8.0f;
            v[1].y = 0.0f;
            v[1].z = 0.0f;
            v[1].x += x;
            v[1].y += y;
            v[2].x = 0.0f;
            v[2].y = 8.0f;
            v[2].z = 0.0f;
            v[2].x += x;
            v[2].y += y;
            v[3].x = 8.0f;
            v[3].y = 8.0f;
            v[3].z = 0.0f;
            v[3].x += x;
            v[3].y += y;
            color = a << 24 | (D_08A29798 >> 16 & 0xFF) << 16 | (D_08A29798 >> 8 & 0xFF) << 8 | (D_08A29798 & 0xFF);
            v[0].color = v[1].color = v[2].color = v[3].color = color;
            v[0].u = (float)u;
            v[0].v = (float)w;
            v[1].u = (float)(u + font->w - 1);
            v[1].v = (float)w;
            v[2].u = (float)u;
            v[2].v = (float)(w + font->h - 1);
            v[3].u = (float)(u + font->w - 1);
            v[3].v = (float)(w + font->h - 1);
            sceKernelDcacheWritebackRange(v, 4 * sizeof(TexColorVertex));
            sceGuDrawArray(4, 0x80019F, 4, 0, v);
        }
        x += (float)step;
        pos += rate;
    }
    return 1;
}
