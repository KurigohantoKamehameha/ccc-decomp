#include "game/tex_ref.h"
#include "game/texture.h"

extern "C" {
unsigned int *TexRef_WriteImageCmds(TexRef *o, unsigned int *p);
}

inline int Log2(int v)
{
    return 31 - __builtin_allegrex_clz(v);
}

unsigned int *TexRef_WriteImageCmds(TexRef *texRef, unsigned int *p)
{
    *p++ = ((TexImage *)((Texture *)texRef->texture)->image)->swizzled | 0xC2000000;
    *p++ = 0xC3000000 | (((((TexImage *)((Texture *)texRef->texture)->image)->format >> 8) & 1) << 8) |
           ((TexImage *)((Texture *)texRef->texture)->image)->format;
    int hb = __builtin_allegrex_clz(((TexImage *)((Texture *)texRef->texture)->image)->height);
    unsigned int c = (unsigned int)((TexImage *)((Texture *)texRef->texture)->image)->data;
    int wb = __builtin_allegrex_clz(((TexImage *)((Texture *)texRef->texture)->image)->width);
    int tw = 31 - wb;
    int th = 31 - hb;
    int pitch = ((TexImage *)((Texture *)texRef->texture)->image)->bufferWidth;
    *p++ = (((c >> 24) & 0xF) << 16) | 0xA8000000 | pitch;
    *p++ = (c & 0xFFFFFF) | 0xA0000000;
    *p++ = (th << 8) | 0xB8000000 | tw;
    *p++ = 0xC9010100;
    *p++ = 0xCB000000;
    return p;
}
