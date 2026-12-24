#include "game/mob_funcs.h"

extern "C" {
typedef struct Key {
    float f0, x, y, w, h, f14, f18, rot, f20, f24;
    int c0, c1;
    int flags;
} Key;

#define LERP(OUT, A, B)                                                                                                \
    if (f & (A))                                                                                                       \
        v0 += (v1 - v0) * (float)n0 / (float)d0;                                                                       \
    else if (f & (B))                                                                                                  \
        v0 = v1 + (v0 - v1) * (float)n1 / (float)d1;                                                                   \
    else                                                                                                               \
        v0 += (v1 - v0) / len * t;                                                                                     \
    OUT = v0;

#define MIX(a, b) (unsigned char)((float)(a) + ((float)(b) - (float)(a)) / len * t)

#define MC(OUT, C0, C1)                                                                                                \
    do {                                                                                                               \
        int _c0 = (C0);                                                                                                \
        unsigned int _r = _c0 & 0xFF;                                                                                  \
        int _c1 = (C1);                                                                                                \
        unsigned int _b = (_c0 >> 16) & 0xFF;                                                                          \
        unsigned int _g = (_c0 >> 8) & 0xFF;                                                                           \
        unsigned int _a = (_c0 >> 24) & 0xFF;                                                                          \
        _r = MIX(_r, (unsigned int)(_c1 & 0xFF));                                                                      \
        _b = MIX(_b, (unsigned int)((_c1 >> 16) & 0xFF)) << 16;                                                        \
        _g = (MIX(_g, (unsigned int)((_c1 >> 8) & 0xFF)) << 8) | _r;                                                   \
        _a = (MIX(_a, (unsigned int)((_c1 >> 24) & 0xFF)) << 24) | _b;                                                 \
        OUT = _g | _a;                                                                                                 \
    } while (0)

void Mob_LerpKey(Mob *self, void *d, void *a, void *b, float len, float t)
{
    float v0, v1;
    int f;
    int n0 = 1, d0 = 1, n1 = 1, d1 = 1;
    len *= 1.0f / 256.0f;
    t *= 1.0f / 256.0f;
    f = ((Key *)b)->flags;
    ((Key *)d)->flags = f;
    v0 = ((Key *)a)->x;
    v1 = ((Key *)b)->x;
    if (f & 0xD3) {
        n0 = (int)(t * t);
        d0 = (int)(len * len);
        while (n0 > 0x40000) {
            n0 /= 2;
            d0 /= 2;
        }
    }
    if (f & 0x32C) {
        n1 = (int)(len - t);
        n1 *= n1;
        d1 = (int)(len * len);
        while (n1 > 0x40000) {
            n1 /= 2;
            d1 /= 2;
        }
    }
    LERP(((Key *)d)->x, 1, 4)
    v0 = ((Key *)a)->y;
    v1 = ((Key *)b)->y;
    LERP(((Key *)d)->y, 2, 8)
    v0 = ((Key *)a)->w;
    v1 = ((Key *)b)->w;
    LERP(((Key *)d)->w, 0x40, 0x100)
    v0 = ((Key *)a)->h;
    v1 = ((Key *)b)->h;
    LERP(((Key *)d)->h, 0x80, 0x200)
    v0 = ((Key *)a)->rot;
    v1 = ((Key *)b)->rot;
    LERP(((Key *)d)->rot, 0x10, 0x20)
    MC(((Key *)d)->c0, ((Key *)a)->c0, ((Key *)b)->c0);
    MC(((Key *)d)->c1, ((Key *)a)->c1, ((Key *)b)->c1);
}
}
