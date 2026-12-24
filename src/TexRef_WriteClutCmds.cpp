#include "game/tex_ref.h"
#include "game/texture.h"

extern "C" {
unsigned int TexRef_GetClutBlocks(TexRef *);

unsigned int *TexRef_WriteClutCmds(TexRef *o, unsigned int *c)
{
    unsigned short f = ((TexImage *)((Texture *)o->texture)->image)->format;
    if (f == 4 || f == 5 || f == 6 || f == 7) {
        unsigned int k, v;
        *c++ = ((Palette *)((Texture *)o->texture)->palette)->format | 0xC500FF00;
        k = TexRef_GetClutBlocks(o);
        v = (unsigned int)(((Palette *)((Texture *)o->texture)->palette)->colors);
        *c++ = 0xB1000000 | ((v >> 24) & 0xF) << 16;
        *c++ = 0xB0000000 | (v & 0xFFFFFF);
        *c++ = 0xC4000000 | k;
    }
    return c;
}
}
