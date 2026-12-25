#include "game/palette.h"
#include "game/color4444_funcs.h"
#include "game/color5551_funcs.h"
#include "game/color565_funcs.h"
#include "game/libc_funcs.h"
#include "game/palette_funcs.h"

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
    case 3: {
        Pixel *pixels = (Pixel *)((short *)t->colors);
        for (int i = 0; i < t->count; i++) {
            if (pixels[i].c.r == r && pixels[i].c.g == g && pixels[i].c.b == b)
                pixels[i].word = 0;
        }
        break;
    }
    case 1:
        CLEAR_KEY(PACK5551)
        break;
    case 0:
        CLEAR_KEY(PACK565)
        break;
    case 2:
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
    case 3:
        ROTATE(u32)
        break;
    case 0:
    case 1:
    case 2:
        ROTATE(u16)
        break;
    }
}

int Palette_GetKind(Palette *palette)
{
    int r = -1;
    if (palette) {
        if (palette->count == 0x10) {
            switch (palette->format) {
            case 0:
            case 1:
            case 2:
                r = 0;
                break;
            case 3:
                r = 1;
                break;
            }
        } else if (palette->count == 0x100) {
            switch (palette->format) {
            case 0:
            case 1:
            case 2:
                r = 2;
                break;
            case 3:
                r = 3;
                break;
            }
        }
    }
    return r;
}

int Palette_GetFormat(Palette *palette)
{
    int r = -1;
    if (palette) {
        switch (palette->format) {
        case 0:
            r = 1;
            break;
        case 1:
            r = 0;
            break;
        case 2:
            r = 2;
            break;
        case 3:
            r = 3;
            break;
        }
    }
    return r;
}

int Palette_GetColorCount(int t)
{
    switch (t) {
    case 0:
        return 0x10;
    case 1:
        return 0x10;
    case 2:
        return 0x100;
    case 3:
        return 0x100;
    }
    return 0;
}

int Palette_Copy16x16(Palette *palette, void *dst)
{
    if (!dst)
        return 0;
    if (Palette_GetKind(palette) != 0)
        return 0;
    memcpy(dst, palette->colors, 0x20);
    return 1;
}

unsigned char Palette_Copy16x32(Palette *p0, int p1)
{
    if (p1 == 0) {
        return 0;
    }
    int r0 = Palette_GetKind(p0);
    if (r0 != 0x1) {
        return 0;
    }
    memcpy((void *)p1, p0->colors, 0x40);
    return 0x1;
}

int Palette_Copy256x16(Palette *palette, void *dst)
{
    if (!dst)
        return 0;
    if (Palette_GetKind(palette) != 2)
        return 0;
    memcpy(dst, palette->colors, 0x200);
    return 1;
}

int Palette_Copy256x32(Palette *palette, void *dst)
{
    if (!dst)
        return 0;
    if (Palette_GetKind(palette) != 3)
        return 0;
    memcpy(dst, palette->colors, 0x400);
    return 1;
}

int Palette_CopyIf16x32(void *x, Palette *palette)
{
    if (!palette)
        return 0;
    if (Palette_GetKind(palette) != 1)
        return 0;
    return Palette_Copy16x32(palette, (int)x);
}

void Palette_ToGray(void *a, void *b, int c)
{
    int n = Palette_GetColorCount((int)a);
    for (int i = 0; i < n; i++)
        Palette_ColorToGray((int)a, (int)b, (void *)c, i);
}

void Palette_ToSepia(int arg0, int arg1, int arg2)
{
    int temp_v0;
    int var_s3;

    temp_v0 = Palette_GetColorCount(arg0);
    var_s3 = 0;
    if (var_s3 < temp_v0) {
        do {
            Palette_ColorToSepia(arg0, arg1, (void *)arg2, var_s3);
            var_s3 += 1;
        } while (var_s3 < temp_v0);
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
    case 0:
        c = X1(r, g, b, a);
        break;
    case 1:
        c = X2(r, g, b, a);
        break;
    case 2:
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
        case 0:
            c = X1(r, g, b, a);
            break;
        case 1:
            c = X2(r, g, b, a);
            break;
        case 2:
            c = X3(r, g, b, a);
            break;
        }
        W(p, i, c);
    }
}

void Palette_SetColor(int psm, int fmt, void *p, int i, int r, int g, int b, int a)
{
    int n = Palette_GetColorCount(psm);
    switch (psm) {
    case 0:
        if (i >= 0 && i < n) {
            unsigned short c = *(unsigned short *)p;
            switch (fmt) {
            case 0:
                c = X1(r, g, b, a);
                break;
            case 1:
                c = X2(r, g, b, a);
                break;
            case 2:
                c = X3(r, g, b, a);
                break;
            }
            W(p, i, c);
        }
        break;
    case 1:
        if (i >= 0 && i < n)
            ((unsigned *)p)[i] = X4(r, g, b, a);
        break;
    case 2:
        if (i >= 0 && i < n) {
            unsigned short c = *(unsigned short *)p;
            switch (fmt) {
            case 0:
                c = X1(r, g, b, a);
                break;
            case 1:
                c = X2(r, g, b, a);
                break;
            case 2:
                c = X3(r, g, b, a);
                break;
            }
            W(p, i, c);
        }
        break;
    case 3:
        if (i >= 0 && i < n)
            ((unsigned *)p)[i] = X4(r, g, b, a);
        break;
    }
}

struct Color {
    unsigned int v;
};

extern "C" {
struct Color Color8888_ToGray(struct Color);
}

void Palette_ColorToGray(int a0, int a1, void *a2, int a3)
{
    int n = Palette_GetColorCount(a0);
    switch (a0) {
    case 0:
        if (a3 >= 0 && a3 < n) {
            unsigned short *p = (unsigned short *)a2;
            unsigned short v = *p;
            switch (a1) {
            case 0:
                v = Color5551_ToGray(v);
                break;
            case 1:
                v = Color565_ToGray(v);
                break;
            case 2:
                v = Color4444_ToGray(v);
                break;
            }
            p[a3] = v;
        }
        break;
    case 1:
        if (a3 >= 0 && a3 < n) {
            struct Color *color = (struct Color *)a2;
            struct Color c = color[a3];
            c = Color8888_ToGray(c);
            color[a3] = c;
        }
        break;
    case 2:
        if (a3 >= 0 && a3 < n) {
            unsigned short *p = (unsigned short *)a2;
            unsigned short v = *p;
            switch (a1) {
            case 0:
                v = Color5551_ToGray(v);
                break;
            case 1:
                v = Color565_ToGray(v);
                break;
            case 2:
                v = Color4444_ToGray(v);
                break;
            }
            p[a3] = v;
        }
        break;
    case 3:
        if (a3 >= 0 && a3 < n) {
            struct Color *color = (struct Color *)a2;
            struct Color c = color[a3];
            c = Color8888_ToGray(c);
            color[a3] = c;
        }
        break;
    }
}

extern "C" {
struct Color Color8888_ToSepia(struct Color);
}

void Palette_ColorToSepia(int a0, int a1, void *a2, int a3)
{
    int n = Palette_GetColorCount(a0);
    switch (a0) {
    case 0:
        if (a3 >= 0 && a3 < n) {
            unsigned short *p = (unsigned short *)a2;
            unsigned short v = *p;
            switch (a1) {
            case 0:
                v = Color5551_ToSepia(v);
                break;
            case 1:
                v = Color565_ToSepia(v);
                break;
            case 2:
                v = Color4444_ToSepia(v);
                break;
            }
            p[a3] = v;
        }
        break;
    case 1:
        if (a3 >= 0 && a3 < n) {
            struct Color *color = (struct Color *)a2;
            struct Color c = color[a3];
            c = Color8888_ToSepia(c);
            color[a3] = c;
        }
        break;
    case 2:
        if (a3 >= 0 && a3 < n) {
            unsigned short *p = (unsigned short *)a2;
            unsigned short v = *p;
            switch (a1) {
            case 0:
                v = Color5551_ToSepia(v);
                break;
            case 1:
                v = Color565_ToSepia(v);
                break;
            case 2:
                v = Color4444_ToSepia(v);
                break;
            }
            p[a3] = v;
        }
        break;
    case 3:
        if (a3 >= 0 && a3 < n) {
            struct Color *color = (struct Color *)a2;
            struct Color c = color[a3];
            c = Color8888_ToSepia(c);
            color[a3] = c;
        }
        break;
    }
}
