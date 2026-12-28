#include "game/palette.h"
#include "game/color4444_funcs.h"
#include "game/color5551_funcs.h"
#include "game/color565_funcs.h"
#include "game/libc_funcs.h"
#include "game/palette_funcs.h"
#include "game/gu.h"

typedef unsigned short u16;

union Pixel {
    struct {
        unsigned char r, g, b, a;
    } c;

    int word;
};

#define PACK565(r, g, b) (u16)((b >> 3) << 11 | (g >> 2) << 5 | r >> 3)
#define PACK5551(r, g, b) (u16)(0x8000 | (b >> 3) << 10 | (g >> 3) << 5 | r >> 3)
#define PACK4444(r, g, b) (u16)(0xF000 | (b >> 4) << 8 | (g >> 4) << 4 | r >> 4)
#define CLEAR_KEY(PACK)                                                                                                \
    {                                                                                                                  \
        short *pixels = ((short *)t->colors);                                                                          \
        for (int i = 0; i < t->count; i++) {                                                                           \
            if (PACK(r, g, b) == (u16)pixels[i])                                                                       \
                pixels[i] = 0;                                                                                         \
        }                                                                                                              \
    }

void Palette_ClearKeyColor(Palette *t, unsigned char r, unsigned char g, unsigned char b)
{
    switch (t->format) {
    case GU_FORMAT_8888: {
        Pixel *pixels = (Pixel *)((short *)t->colors);
        for (int i = 0; i < t->count; i++) {
            if (pixels[i].c.r == r && pixels[i].c.g == g && pixels[i].c.b == b)
                pixels[i].word = 0;
        }
        break;
    }
    case GU_FORMAT_5551:
        CLEAR_KEY(PACK5551)
        break;
    case GU_FORMAT_565:
        CLEAR_KEY(PACK565)
        break;
    case GU_FORMAT_4444:
        CLEAR_KEY(PACK4444)
        break;
    }
}

typedef unsigned int u32;

#define ROTATE(T)                                                                                                      \
    {                                                                                                                  \
        T saved;                                                                                                       \
        T *c = (T *)p->colors + row * 16;                                                                              \
        if (back == 0) {                                                                                               \
            memcpy(&saved, &c[from], sizeof(T));                                                                       \
            memcpy(&c[from], &c[to], (count - 1) * sizeof(T));                                                         \
            memcpy(&c[from + count - 1], &saved, sizeof(T));                                                           \
        } else {                                                                                                       \
            memcpy(&saved, &c[from], sizeof(T));                                                                       \
            int last = from - 1;                                                                                       \
            for (int i = 0; i < count - 1; i++, last--) {                                                              \
                const T *src = &c[last];                                                                               \
                memcpy(&c[from - i], src, sizeof(T));                                                                  \
            }                                                                                                          \
            memcpy(&c[start], &saved, sizeof(T));                                                                      \
        }                                                                                                              \
    }

void Palette_Rotate(Palette *p, unsigned char row, unsigned char start, unsigned char count, unsigned char back)
{
    int from = start, to;
    if (count == 0)
        return;
    if (back == 1) {
        from = start + count - 1;
        to = start;
    } else {
        to = start + 1;
    }
    switch (p->format) {
    case GU_FORMAT_8888:
        ROTATE(u32)
        break;
    case GU_FORMAT_565:
    case GU_FORMAT_5551:
    case GU_FORMAT_4444:
        ROTATE(u16)
        break;
    }
}

int Palette_GetKind(Palette *palette)
{
    int kind = -1;
    if (palette) {
        if (palette->count == 0x10) {
            switch (palette->format) {
            case GU_FORMAT_565:
            case GU_FORMAT_5551:
            case GU_FORMAT_4444:
                kind = PALETTE_16_COLORS_16BIT;
                break;
            case GU_FORMAT_8888:
                kind = PALETTE_16_COLORS_32BIT;
                break;
            }
        } else if (palette->count == 0x100) {
            switch (palette->format) {
            case GU_FORMAT_565:
            case GU_FORMAT_5551:
            case GU_FORMAT_4444:
                kind = PALETTE_256_COLORS_16BIT;
                break;
            case GU_FORMAT_8888:
                kind = PALETTE_256_COLORS_32BIT;
                break;
            }
        }
    }
    return kind;
}

int Palette_GetFormat(Palette *palette)
{
    int format = -1;
    if (palette) {
        switch (palette->format) {
        case GU_FORMAT_565:
            format = PALETTE_FORMAT_565;
            break;
        case GU_FORMAT_5551:
            format = PALETTE_FORMAT_5551;
            break;
        case GU_FORMAT_4444:
            format = PALETTE_FORMAT_4444;
            break;
        case GU_FORMAT_8888:
            format = PALETTE_FORMAT_8888;
            break;
        }
    }
    return format;
}

int Palette_GetColorCount(int kind)
{
    switch (kind) {
    case PALETTE_16_COLORS_16BIT:
        return 0x10;
    case PALETTE_16_COLORS_32BIT:
        return 0x10;
    case PALETTE_256_COLORS_16BIT:
        return 0x100;
    case PALETTE_256_COLORS_32BIT:
        return 0x100;
    }
    return 0;
}

int Palette_Copy16x16(Palette *palette, void *dst)
{
    if (!dst)
        return 0;
    if (Palette_GetKind(palette) != PALETTE_16_COLORS_16BIT)
        return 0;
    memcpy(dst, palette->colors, 0x20);
    return 1;
}

unsigned char Palette_Copy16x32(Palette *palette, int dst)
{
    if (dst == 0) {
        return 0;
    }
    int kind = Palette_GetKind(palette);
    if (kind != PALETTE_16_COLORS_32BIT) {
        return 0;
    }
    memcpy((void *)dst, palette->colors, 0x40);
    return 0x1;
}

int Palette_Copy256x16(Palette *palette, void *dst)
{
    if (!dst)
        return 0;
    if (Palette_GetKind(palette) != PALETTE_256_COLORS_16BIT)
        return 0;
    memcpy(dst, palette->colors, 0x200);
    return 1;
}

int Palette_Copy256x32(Palette *palette, void *dst)
{
    if (!dst)
        return 0;
    if (Palette_GetKind(palette) != PALETTE_256_COLORS_32BIT)
        return 0;
    memcpy(dst, palette->colors, 0x400);
    return 1;
}

int Palette_CopyIf16x32(void *dst, Palette *palette)
{
    if (!palette)
        return 0;
    if (Palette_GetKind(palette) != PALETTE_16_COLORS_32BIT)
        return 0;
    return Palette_Copy16x32(palette, (int)dst);
}

void Palette_ToGray(void *kind, void *format, int colors)
{
    int count = Palette_GetColorCount((int)kind);
    for (int i = 0; i < count; i++)
        Palette_ColorToGray((int)kind, (int)format, (void *)colors, i);
}

void Palette_ToSepia(int kind, int format, int colors)
{
    int count;
    int i;

    count = Palette_GetColorCount(kind);
    i = 0;
    if (i < count) {
        do {
            Palette_ColorToSepia(kind, format, (void *)colors, i);
            i += 1;
        } while (i < count);
    }
}

static __inline int Q(int v, float m)
{
    return (int)(v / 255.0f * m);
}

static __inline unsigned short X1(int r, int g, int b, int a)
{
    int h = Q(r, 31.0f), i = Q(g, 31.0f), j = Q(b, 31.0f);
    return (((a) != 0) & 0x1F) << 15 | (j & 0x1F) << 10 | (i & 0x1F) << 5 | (h & 0x1F);
}

static __inline unsigned short X2(int r, int g, int b, int a)
{
    int h = Q(r, 31.0f), i = Q(g, 63.0f), j = Q(b, 31.0f);
    return (j & 0x1F) << 11 | (i & 0x3F) << 5 | (h & 0x1F);
}

static __inline unsigned short X3(int r, int g, int b, int a)
{
    int h = Q(r, 15.0f), i = Q(g, 15.0f), j = Q(b, 15.0f), k = Q(a, 15.0f);
    return (k & 0xF) << 12 | (j & 0xF) << 8 | (i & 0xF) << 4 | (h & 0xF);
}

static __inline unsigned short Conv(unsigned short c, int fmt, int r, int g, int b, int a)
{
    switch (fmt) {
    case PALETTE_FORMAT_5551:
        c = X1(r, g, b, a);
        break;
    case PALETTE_FORMAT_565:
        c = X2(r, g, b, a);
        break;
    case PALETTE_FORMAT_4444:
        c = X3(r, g, b, a);
        break;
    }
}

static __inline unsigned X4(int r, int g, int b, int a)
{
    unsigned h = a << 24 | b << 16, l = g << 8 | r;
    return h | l;
}

#define W(p, i, c)                                                                                                     \
    {                                                                                                                  \
        int o = i * 2;                                                                                                 \
        *(unsigned short *)((char *)p + o) = c;                                                                        \
    }

static __inline void Set(void *p, int n, int fmt, int i, int r, int g, int b, int a)
{
    if (i >= 0 && i < n) {
        unsigned short c = *(unsigned short *)p;
        switch (fmt) {
        case PALETTE_FORMAT_5551:
            c = X1(r, g, b, a);
            break;
        case PALETTE_FORMAT_565:
            c = X2(r, g, b, a);
            break;
        case PALETTE_FORMAT_4444:
            c = X3(r, g, b, a);
            break;
        }
        W(p, i, c);
    }
}

void Palette_SetColor(int psm, int fmt, void *colors, int index, int r, int g, int b, int a)
{
    int count = Palette_GetColorCount(psm);
    switch (psm) {
    case PALETTE_16_COLORS_16BIT:
        if (index >= 0 && index < count) {
            unsigned short c = *(unsigned short *)colors;
            switch (fmt) {
            case PALETTE_FORMAT_5551:
                c = X1(r, g, b, a);
                break;
            case PALETTE_FORMAT_565:
                c = X2(r, g, b, a);
                break;
            case PALETTE_FORMAT_4444:
                c = X3(r, g, b, a);
                break;
            }
            W(colors, index, c);
        }
        break;
    case PALETTE_16_COLORS_32BIT:
        if (index >= 0 && index < count)
            ((unsigned *)colors)[index] = X4(r, g, b, a);
        break;
    case PALETTE_256_COLORS_16BIT:
        if (index >= 0 && index < count) {
            unsigned short c = *(unsigned short *)colors;
            switch (fmt) {
            case PALETTE_FORMAT_5551:
                c = X1(r, g, b, a);
                break;
            case PALETTE_FORMAT_565:
                c = X2(r, g, b, a);
                break;
            case PALETTE_FORMAT_4444:
                c = X3(r, g, b, a);
                break;
            }
            W(colors, index, c);
        }
        break;
    case PALETTE_256_COLORS_32BIT:
        if (index >= 0 && index < count)
            ((unsigned *)colors)[index] = X4(r, g, b, a);
        break;
    }
}

struct Color {
    unsigned int v;
};

extern "C" {
struct Color Color8888_ToGray(struct Color);
}

void Palette_ColorToGray(int kind, int format, void *colors, int index)
{
    int count = Palette_GetColorCount(kind);
    switch (kind) {
    case PALETTE_16_COLORS_16BIT:
        if (index >= 0 && index < count) {
            unsigned short *p = (unsigned short *)colors;
            unsigned short v = *p;
            switch (format) {
            case PALETTE_FORMAT_5551:
                v = Color5551_ToGray(v);
                break;
            case PALETTE_FORMAT_565:
                v = Color565_ToGray(v);
                break;
            case PALETTE_FORMAT_4444:
                v = Color4444_ToGray(v);
                break;
            }
            p[index] = v;
        }
        break;
    case PALETTE_16_COLORS_32BIT:
        if (index >= 0 && index < count) {
            struct Color *color = (struct Color *)colors;
            struct Color c = color[index];
            c = Color8888_ToGray(c);
            color[index] = c;
        }
        break;
    case PALETTE_256_COLORS_16BIT:
        if (index >= 0 && index < count) {
            unsigned short *p = (unsigned short *)colors;
            unsigned short v = *p;
            switch (format) {
            case PALETTE_FORMAT_5551:
                v = Color5551_ToGray(v);
                break;
            case PALETTE_FORMAT_565:
                v = Color565_ToGray(v);
                break;
            case PALETTE_FORMAT_4444:
                v = Color4444_ToGray(v);
                break;
            }
            p[index] = v;
        }
        break;
    case PALETTE_256_COLORS_32BIT:
        if (index >= 0 && index < count) {
            struct Color *color = (struct Color *)colors;
            struct Color c = color[index];
            c = Color8888_ToGray(c);
            color[index] = c;
        }
        break;
    }
}

extern "C" {
struct Color Color8888_ToSepia(struct Color);
}

void Palette_ColorToSepia(int kind, int format, void *colors, int index)
{
    int count = Palette_GetColorCount(kind);
    switch (kind) {
    case PALETTE_16_COLORS_16BIT:
        if (index >= 0 && index < count) {
            unsigned short *p = (unsigned short *)colors;
            unsigned short v = *p;
            switch (format) {
            case PALETTE_FORMAT_5551:
                v = Color5551_ToSepia(v);
                break;
            case PALETTE_FORMAT_565:
                v = Color565_ToSepia(v);
                break;
            case PALETTE_FORMAT_4444:
                v = Color4444_ToSepia(v);
                break;
            }
            p[index] = v;
        }
        break;
    case PALETTE_16_COLORS_32BIT:
        if (index >= 0 && index < count) {
            struct Color *color = (struct Color *)colors;
            struct Color c = color[index];
            c = Color8888_ToSepia(c);
            color[index] = c;
        }
        break;
    case PALETTE_256_COLORS_16BIT:
        if (index >= 0 && index < count) {
            unsigned short *p = (unsigned short *)colors;
            unsigned short v = *p;
            switch (format) {
            case PALETTE_FORMAT_5551:
                v = Color5551_ToSepia(v);
                break;
            case PALETTE_FORMAT_565:
                v = Color565_ToSepia(v);
                break;
            case PALETTE_FORMAT_4444:
                v = Color4444_ToSepia(v);
                break;
            }
            p[index] = v;
        }
        break;
    case PALETTE_256_COLORS_32BIT:
        if (index >= 0 && index < count) {
            struct Color *color = (struct Color *)colors;
            struct Color c = color[index];
            c = Color8888_ToSepia(c);
            color[index] = c;
        }
        break;
    }
}
