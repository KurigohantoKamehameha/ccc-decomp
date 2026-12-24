#include "game/gfx_cmds.h"
#include "game/gfx_vertex.h"
#include "game/funcs.h"
#include "game/protos.h"
extern "C" TexColorVertex *sceGuGetMemory(int);
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" void Gfx_FlipQuad(TexColorVertex *v, int b);

extern "C" int Gfx_DrawTriangle(TexColorVertex *src, int a, TexColorVertex *texColorVertex, int c, int layer, int pri, float dx, float dy)
{
    GfxPolyCmd *cmd = (GfxPolyCmd *)GfxCmd_New(0x20);
    if (cmd) {
        int i;
        GfxCmd_Push(cmd, layer, pri);
        cmd->type = 0xA;
        cmd->vertices = sceGuGetMemory(0x48);
        memcpy(cmd->vertices, src, 0x48);
        for (i = 0; i < 3; i++) {
            cmd->vertices[i].x += dx;
            cmd->vertices[i].y += dy;
        }
        cmd->dx = dx;
        cmd->dy = dy;
        cmd->blend = a;
        cmd->flip = (int)texColorVertex;
        cmd->texture = c;
        Gfx_FlipQuad(cmd->vertices, (int)texColorVertex);
        return 1;
    }
    return 0;
}
