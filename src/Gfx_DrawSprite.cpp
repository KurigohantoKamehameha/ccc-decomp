#include "game/tex_ref.h"
#include "game/gfx_vertex.h"
#include "game/gfx_cmds.h"

struct TexInfo {
    char pad0[0x14];
    unsigned int flags;
};

struct TexSet {
    char pad0[8];
    TexInfo *info;
};

extern "C" GfxQuadCmd *GfxCmd_New(int);
extern "C" int GfxCmd_Push(GfxQuadCmd *, int, int);
extern "C" TexRef *TexBank_GetImage(int tex);
extern "C" void Gfx_RotatePoint(float *x, float *y, float rot);
extern "C" void Gfx_FlipQuad(TexColorVertex *v, int b);

extern "C" int Gfx_DrawSprite(
    int color, int a, int b, int tex, int layer, int pri, float x, float y, float sx, float sy, float rot)
{
    TexRef *t = TexBank_GetImage(tex);
    GfxQuadCmd *cmd;
    if (t == 0 || (((TexSet *)t->texture)->info->flags & 1) == 0)
        return 0;
    cmd = (GfxQuadCmd *)GfxCmd_New(0x80);
    if (cmd) {
        float hw;
        float hh;
        int i;
        GfxCmd_Push(cmd, layer, pri);
        cmd->type = 0xB;
        hw = (float)t->halfWidth * sx;
        hh = (float)t->halfHeight * sy;
        cmd->vertices[0].x = -hw;
        cmd->vertices[0].y = -hh;
        cmd->vertices[1].x = hw;
        cmd->vertices[1].y = -hh;
        cmd->vertices[2].x = -hw;
        cmd->vertices[2].y = hh;
        cmd->vertices[3].x = hw;
        cmd->vertices[3].y = hh;
        for (i = 0; i < 4; i++)
            Gfx_RotatePoint(&cmd->vertices[i].x, &cmd->vertices[i].y, rot);
        for (i = 0; i < 4; i++) {
            cmd->vertices[i].color = color;
            cmd->vertices[i].x += x;
            cmd->vertices[i].y += y;
        }
        cmd->offsetX = 0.0f;
        cmd->offsetY = 0.0f;
        cmd->flip = b;
        cmd->blend = a;
        cmd->texture = tex;
        Gfx_FlipQuad(cmd->vertices, cmd->flip);
        return 1;
    }
    return 0;
}
