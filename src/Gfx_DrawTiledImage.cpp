#include "game/tex_ref.h"
#include "game/gfx_cmds.h"

extern "C" {
struct C {
    char p[0x14];
    unsigned int flags;
};

struct B {
    char p[8];
    struct C *image;
};

struct TexRef *TexBank_GetImage(int);
struct GfxQuadCmd *GfxCmd_New(int);
void GfxCmd_Push(struct GfxQuadCmd *, int, int);
void *memcpy(void *, const void *, unsigned int);
void Gfx_FlipQuad(void *, int);

int Gfx_DrawTiledImage(float x, float y, TexColorVertex *src, int a, int b, int id, int c, int d)
{
    struct TexRef *o = TexBank_GetImage(id);
    struct GfxQuadCmd *e;
    if (!o || !(((struct B *)o->texture)->image->flags & 1))
        return 0;
    e = GfxCmd_New(0x80);
    if (!e)
        return 0;
    GfxCmd_Push(e, c, d);
    e->type = 0xB;
    memcpy(&e->vertices, src, 0x60);
    e->offsetX = x;
    e->offsetY = y;
    e->blend = a;
    e->flip = b;
    e->texture = id;
    Gfx_FlipQuad(&e->vertices, e->flip);
    return 1;
}
}
