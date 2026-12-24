#include "game/tex_ref.h"
struct C { char p[0x14]; unsigned int f14; };
struct B { char p[8]; struct C *f8; };

struct E { int f0; int f4; float f8; float fC; int f10; int f14; int f18; char f1C[0x60]; };
struct TexRef *TexBank_GetImage(int); struct E *GfxCmd_New(int); void GfxCmd_Push(struct E *, int, int); void *memcpy(void *, const void *, unsigned int); void Gfx_FlipQuad(void *, int);
int Gfx_DrawTiledImage(float x, float y, void *src, int a, int b, int id, int c, int d){ struct TexRef *o = TexBank_GetImage(id); struct E *e; if (!o || !(((struct B *)o->texture)->f8->f14 & 1)) return 0; e = GfxCmd_New(0x80); if (!e) return 0; GfxCmd_Push(e, c, d); e->f0 = 0xB; memcpy(e->f1C, src, 0x60); e->f8 = x; e->fC = y; e->f18 = a; e->f10 = b; e->f14 = id; Gfx_FlipQuad(e->f1C, e->f10); return 1; }
