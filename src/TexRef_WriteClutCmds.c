typedef struct Img { unsigned short fmt; } Img;
typedef struct Clut { unsigned short id; char pad[0xA]; unsigned int fC; } Clut;
typedef struct Tex { char pad[8]; Img *img; Clut *clut; } Tex;
typedef struct O { char pad[0x14]; Tex *t; } O;
unsigned int TexRef_GetClutBlocks(O *);
unsigned int *TexRef_WriteClutCmds(O *o, unsigned int *c)
{
    unsigned short f = o->t->img->fmt;
    if (f == 4 || f == 5 || f == 6 || f == 7) {
        unsigned int k, v;
        *c++ = o->t->clut->id | 0xC500FF00;
        k = TexRef_GetClutBlocks(o);
        v = o->t->clut->fC;
        *c++ = 0xB1000000 | ((v >> 24) & 0xF) << 16;
        *c++ = 0xB0000000 | (v & 0xFFFFFF);
        *c++ = 0xC4000000 | k;
    }
    return c;
}
