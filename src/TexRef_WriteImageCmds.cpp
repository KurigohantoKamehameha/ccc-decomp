#include "game/tex_ref.h"

typedef struct { unsigned short f0, f2, f4, f6, f8, fA; int fC; unsigned int f10; } Tex;
typedef struct { int pad0[2]; Tex *f8; } Mid;

extern "C" {
unsigned int *TexRef_WriteImageCmds(TexRef *o, unsigned int *p);
}
inline int Log2(int v) { return 31 - __builtin_allegrex_clz(v); }
unsigned int *TexRef_WriteImageCmds(TexRef *o, unsigned int *p)
{

    *p++ = ((Mid *)o->texture)->f8->f2 | 0xC2000000;
    *p++ = 0xC3000000 | (((((Mid *)o->texture)->f8->f0 >> 8) & 1) << 8) | ((Mid *)o->texture)->f8->f0;
    int hb = __builtin_allegrex_clz(((Mid *)o->texture)->f8->f6); unsigned int c = ((Mid *)o->texture)->f8->f10;
    int wb = __builtin_allegrex_clz(((Mid *)o->texture)->f8->f4);
    int tw = 31 - wb; int th = 31 - hb;
    int pitch = ((Mid *)o->texture)->f8->f8;
    *p++ = (((c >> 24) & 0xF) << 16) | 0xA8000000 | pitch;
    *p++ = (c & 0xFFFFFF) | 0xA0000000;
    *p++ = (th << 8) | 0xB8000000 | tw;
    *p++ = 0xC9010100;
    *p++ = 0xCB000000;
    return p;
}
