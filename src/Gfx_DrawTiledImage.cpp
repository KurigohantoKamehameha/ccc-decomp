#include "game/tex_ref.h"
#include "game/gfx_cmds.h"
#include "game/gfx_cmd_funcs.h"
#include "game/gfx_funcs.h"
#include "game/libc_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
struct C {
    char p[0x14];
    unsigned int flags;
};

struct B {
    char p[8];
    struct C *image;
};

int Gfx_DrawTiledImage(float x, float y, TexColorVertex *src, int a, int b, int id, int c, int d)
{
    struct TexRef *o = TexBank_GetImage(id);
    struct GfxQuadCmd *e;
    if (!o || !(((struct B *)o->texture)->image->flags & 1))
        return 0;
    e = (GfxQuadCmd *)GfxCmd_New(0x80);
    if (!e)
        return 0;
    GfxCmd_Push((GfxCmd *)e, c, d);
    e->type = 0xB;
    memcpy(&e->vertices, src, 0x60);
    e->offsetX = x;
    e->offsetY = y;
    e->blend = a;
    e->flip = b;
    e->texture = id;
    Gfx_FlipQuad((TexColorVertex *)&e->vertices, e->flip);
    return 1;
}
}
