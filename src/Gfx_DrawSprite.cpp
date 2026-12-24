#include "game/tex_ref.h"
#include "game/gfx_vertex.h"
struct CmdS { int type; CmdS *next; float offsetX; float offsetY; int b; int tex; int a; TexColorVertex v[4]; int pad; };
struct TexInfo { char pad0[0x14]; unsigned int flags; };
struct TexSet { char pad0[8]; TexInfo *info; };

extern "C" CmdS *GfxCmd_New(int);
extern "C" int GfxCmd_Push(CmdS *, int, int);
extern "C" TexRef *TexBank_GetImage(int tex);
extern "C" void Gfx_RotatePoint(float *x, float *y, float rot);
extern "C" void Gfx_FlipQuad(TexColorVertex *v, int b);
extern "C" int Gfx_DrawSprite(int color, int a, int b, int tex, int layer, int pri, float x, float y, float sx, float sy, float rot)
{
    TexRef *t = TexBank_GetImage(tex);
    CmdS *cmd;
    if (t == 0 || (((TexSet *)t->texture)->info->flags & 1) == 0)
        return 0;
    cmd = (CmdS *)GfxCmd_New(0x80);
    if (cmd) {
        float hw;
        float hh;
        int i;
        GfxCmd_Push(cmd, layer, pri);
        cmd->type = 0xB;
        hw = (float)t->halfWidth * sx;
        hh = (float)t->halfHeight * sy;
        cmd->v[0].x = -hw;
        cmd->v[0].y = -hh;
        cmd->v[1].x = hw;
        cmd->v[1].y = -hh;
        cmd->v[2].x = -hw;
        cmd->v[2].y = hh;
        cmd->v[3].x = hw;
        cmd->v[3].y = hh;
        for (i = 0; i < 4; i++)
            Gfx_RotatePoint(&cmd->v[i].x, &cmd->v[i].y, rot);
        for (i = 0; i < 4; i++) {
            cmd->v[i].color = color;
            cmd->v[i].x += x;
            cmd->v[i].y += y;
        }
        cmd->offsetX = 0.0f;
        cmd->offsetY = 0.0f;
        cmd->b = b;
        cmd->a = a;
        cmd->tex = tex;
        Gfx_FlipQuad(cmd->v, cmd->b);
        return 1;
    }
    return 0;
}
