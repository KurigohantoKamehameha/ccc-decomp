#include "game/tex_ref.h"
#include "game/palette.h"
typedef struct Img { unsigned short fmt; } Img;

typedef struct Tex { char pad[8]; Img *img; Palette *clut; } Tex;

unsigned int TexRef_GetClutBlocks(TexRef *);
unsigned int *TexRef_WriteClutCmds(TexRef *o, unsigned int *c)
{
    unsigned short f = ((Tex *)o->texture)->img->fmt;
    if (f == 4 || f == 5 || f == 6 || f == 7) {
        unsigned int k, v;
        *c++ = ((Tex *)o->texture)->clut->format | 0xC500FF00;
        k = TexRef_GetClutBlocks(o);
        v = ((Tex *)o->texture)->clut->colors;
        *c++ = 0xB1000000 | ((v >> 24) & 0xF) << 16;
        *c++ = 0xB0000000 | (v & 0xFFFFFF);
        *c++ = 0xC4000000 | k;
    }
    return c;
}
