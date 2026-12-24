#include "game/gfx_cmds.h"
#include "game/gfx_vertex.h"
#include "game/gfx_cmd_funcs.h"
#include "game/gfx_funcs.h"
#include "game/libc_funcs.h"
#include "game/psp_funcs.h"

int Gfx_DrawPoly(TexColorVertex *src, int a, int b, int c, int layer, int pri, float dx, float dy)
{
    GfxPolyCmd *cmd = (GfxPolyCmd *)GfxCmd_New(0x20);
    if (cmd) {
        int i;
        GfxCmd_Push((GfxCmd *)cmd, layer, pri);
        cmd->type = 2;
        cmd->vertices = sceGuGetMemory(0x60);
        memcpy(cmd->vertices, src, 0x60);
        for (i = 0; i < 4; i++) {
            cmd->vertices[i].x += dx;
            cmd->vertices[i].y += dy;
        }
        cmd->dx = dx;
        cmd->dy = dy;
        cmd->blend = a;
        cmd->flip = b;
        cmd->texture = c;
        Gfx_FlipQuad(cmd->vertices, b);
        return 1;
    }
    return 0;
}
