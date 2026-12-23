#include "game/effect_texture.h"

struct Img { unsigned short fmt, swz, w, h, stride; char p[6]; void *data; };
struct Clut { unsigned short mode, count; char p[8]; void *data; };
struct Tex { char p[8]; struct Img *img; struct Clut *clut; };

void sceGuClutMode(int, int, int, int); void sceGuClutLoad(int, void *); void func_08997110(int, int, int, int); void func_0899728C(int, int, int, int, void *);
void EffectTexture_Bind(struct EffectTexture *o){ struct Tex *t = o->data; if (t && t->img) { if (t->img->fmt >= 4) { int n; sceGuClutMode(t->clut->mode, 0, 0xFF, 0); n = t->clut->count / 16; if (t->clut->mode == 3) n *= 2; if (n > 0x20) n = 0x20; sceGuClutLoad(n, t->clut->data); } func_08997110(t->img->fmt, 0, 0, t->img->swz); func_0899728C(0, t->img->w, t->img->h, t->img->stride, t->img->data); } }
