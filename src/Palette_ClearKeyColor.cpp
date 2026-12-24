#include "game/palette.h"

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

extern "C" void Palette_ClearKeyColor(Palette *t, unsigned char r, unsigned char g, unsigned char b)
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
