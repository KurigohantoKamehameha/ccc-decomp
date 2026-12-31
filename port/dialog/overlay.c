// See overlay.h. The font is the one the game has loaded: pages with a grid of characters, and a list of what they are.
#include "game/font_globals.h"
#include "game/glyph_map_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_ref.h"
#include "game/tex_ref_funcs.h"

#include "../psp/address.h"
#include "../psp/ge.h"
#include "../psp/texture.h"
#include "overlay.h"

#include <string.h>

#define FONT_IMAGES 0x200000
#define CELL 16
#define PICTURE_STRIDE 256
#define MAX_BYTES 4
#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272
#define BLEND_BY_ALPHA 0x32
#define TEXTURE_LINEAR 0x101
#define TEXTURE_TIMES_COLOR 0x100

typedef struct Glyph {
    short code;
    char bytes[MAX_BYTES];
} Glyph;

typedef struct GlyphTable {
    int count;
    Glyph glyphs[1];
} GlyphTable;

static GeState s_Saved;
static int s_Page;

static void Set(int reg, uint32_t value)
{
    g_Ge.regs[reg] = (uint32_t)reg << 24 | value;
}

void Overlay_Begin(void)
{
    static const uint8_t off[] = {GE_FOG_ON, GE_CULL_ON, GE_DITHER_ON, GE_ALPHA_TEST_ON, GE_DEPTH_TEST_ON, GE_STENCIL_TEST_ON,
        GE_COLOR_TEST_ON, GE_LOGIC_ON, GE_CLEAR_MODE, GE_SMOOTH, GE_MASK_COLOR, GE_MASK_ALPHA, GE_SCISSOR_START};
    unsigned int i;
    s_Saved = g_Ge;
    for (i = 0; i < sizeof(off); i++)
        Set(off[i], 0);
    Set(GE_SCISSOR_END, (SCREEN_HEIGHT - 1) << 10 | (SCREEN_WIDTH - 1));
    // Screen coordinates
    Set(GE_VERTEX_TYPE, 1 << 23);
    Set(GE_BLEND_ON, 1);
    Set(GE_BLEND, BLEND_BY_ALPHA);
}

// Label_Place is for what the game puts into its lists. This is drawn at once.
void Overlay_Place(LabelPlace place)
{
    static uint32_t things;
    Set(GE_PLACE, (++things & 0x7F) << 8 | place);
}

void Overlay_End(void)
{
    g_Renderer->flush();
    g_Ge = s_Saved;
}

static void DrawPart(float x, float y, float width, float height, float u, float v, float right, float bottom, uint32_t color)
{
    GeVertex corners[2];
    int i;
    memset(corners, 0, sizeof(corners));
    corners[0].x = x;
    corners[0].y = y;
    corners[0].u = u;
    corners[0].v = v;
    corners[1].x = x + width;
    corners[1].y = y + height;
    // Half a texel short of the next character, which filtering would mix in
    corners[1].u = right - 0.5f;
    corners[1].v = bottom - 0.5f;
    corners[0].q = corners[1].q = 1.0f;
    for (i = 0; i < 4; i++)
        corners[0].color[i] = corners[1].color[i] = color >> (i * 8) & 0xFF;
    g_Renderer->drawSprite(&corners[0], &corners[1]);
}

static void DrawBox(float x, float y, float width, float height, float u, float v, uint32_t color)
{
    DrawPart(x, y, width, height, u, v, u + CELL, v + CELL, color);
}

void Overlay_Picture(int x, int y, int width, int height, const uint16_t *pixels, int pixelWidth, int pixelHeight)
{
    const uint32_t address = Address_Of(pixels);
    Set(GE_TEXTURE_ON, 1);
    Set(GE_TEXTURE_ADDRESS, address & 0xFFFFFF);
    Set(GE_TEXTURE_STRIDE, (address >> 24) << 16 | PICTURE_STRIDE);
    // Powers of two: 256 by 256
    Set(GE_TEXTURE_SIZE, 8 << 8 | 8);
    Set(GE_TEXTURE_MODE, 0);
    Set(GE_TEXTURE_FORMAT, GE_FORMAT_5650);
    Set(GE_TEXTURE_FILTER, TEXTURE_LINEAR);
    Set(GE_TEXTURE_FUNCTION, 0);
    g_Renderer->begin();
    DrawPart(x, y, width, height, 0, 0, pixelWidth, pixelHeight, 0xFFFFFFFF);
    g_Renderer->end();
}

void Overlay_Fill(int x, int y, int width, int height, uint32_t color)
{
    Set(GE_TEXTURE_ON, 0);
    g_Renderer->begin();
    DrawBox(x, y, width, height, 0, 0, color);
    g_Renderer->end();
}

static void SetCorner(GeVertex *corner, int x, int y, uint32_t color)
{
    int i;
    memset(corner, 0, sizeof(*corner));
    corner->x = (float)x;
    corner->y = (float)y;
    corner->q = 1.0f;
    for (i = 0; i < 4; i++)
        corner->color[i] = color >> (i * 8) & 0xFF;
}

void Overlay_Slope(int x, int y, int width, int height, int slant, uint32_t left, uint32_t right)
{
    GeVertex corners[4];
    SetCorner(&corners[0], x, y, left);
    SetCorner(&corners[1], x + width, y, right);
    SetCorner(&corners[2], x + slant, y + height, left);
    SetCorner(&corners[3], x + slant + width, y + height, right);
    Set(GE_TEXTURE_ON, 0);
    Set(GE_SMOOTH, 1);
    g_Renderer->begin();
    g_Renderer->drawTriangle(&corners[0], &corners[1], &corners[2]);
    g_Renderer->drawTriangle(&corners[2], &corners[1], &corners[3]);
    g_Renderer->end();
    Set(GE_SMOOTH, 0);
}

static int GetLength(const char *text)
{
    unsigned char first = *text;
    int length = first < 0x80 ? 1 : first < 0xE0 ? 2 : first < 0xF0 ? 3 : 4;
    int i;
    for (i = 1; i < length; i++) {
        if (!text[i])
            return i;
    }
    return length;
}

static int FindGlyph(const char *text, int length)
{
    const GlyphTable *table = GlyphMap_GetTable(&g_GlyphMap1);
    int i;
    for (i = 0; table && i < table->count; i++) {
        if (!memcmp(table->glyphs[i].bytes, text, length) && (length == MAX_BYTES || !table->glyphs[i].bytes[length]))
            return i;
    }
    return -1;
}

static int GetAdvance(int size, int length)
{
    return length == 1 ? (size * 9 + 15) / 16 : size;
}

// Selects the page a character is on and tells where. Returns 0 when the font is not there.
static int SelectGlyph(int glyph, int *u, int *v)
{
    TexRef *image = TexBank_GetImage(FONT_IMAGES);
    unsigned int commands[16];
    unsigned int *end;
    unsigned int *at;
    int columns, perPage, page;
    if (!image)
        return 0;
    columns = image->width / CELL;
    perPage = image->height / CELL * columns;
    page = glyph / perPage;
    *u = glyph % perPage % columns * CELL;
    *v = glyph % perPage / columns * CELL;
    if (page == s_Page)
        return 1;
    image = TexBank_GetImage(FONT_IMAGES | page);
    if (!image || !(image->flags & TEX_REF_TEXTURE))
        return 0;
    s_Page = page;
    g_Renderer->end();
    end = TexRef_WriteClutCmds(image, TexRef_WriteImageCmds(image, commands, 0));
    for (at = commands; at < end; at++) {
        g_Ge.regs[*at >> 24] = *at;
        if (*at >> 24 == GE_LOAD_PALETTE)
            Texture_LoadPalette();
    }
    Set(GE_TEXTURE_FILTER, TEXTURE_LINEAR);
    Set(GE_TEXTURE_FUNCTION, TEXTURE_TIMES_COLOR);
    g_Renderer->begin();
    return 1;
}

int Overlay_Text(int x, int y, int width, int height, int size, uint32_t color, const char *text)
{
    const int left = x;
    const int lineHeight = size + 3;
    int lines = 1;
    s_Page = -1;
    Set(GE_TEXTURE_ON, 1);
    g_Renderer->begin();
    while (*text) {
        const int length = GetLength(text);
        const int advance = GetAdvance(size, length);
        const int isBreak = *text == '\n';
        if (isBreak || (x + advance > left + width && x > left)) {
            if ((lines + 1) * lineHeight > height)
                break;
            lines++;
            x = left;
            y += lineHeight;
        }
        if (!isBreak && *text != '\r') {
            int glyph = FindGlyph(text, length);
            int u, v;
            if (glyph >= 0 && SelectGlyph(glyph, &u, &v))
                DrawBox(x, y, size, size, u, v, color);
            x += advance;
        }
        text += length;
    }
    g_Renderer->end();
    return lines;
}

int Overlay_GetTextWidth(int size, const char *text)
{
    int width = 0;
    while (*text) {
        const int length = GetLength(text);
        width += GetAdvance(size, length);
        text += length;
    }
    return width;
}
