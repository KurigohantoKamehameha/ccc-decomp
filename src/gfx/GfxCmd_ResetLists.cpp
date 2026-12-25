#include "game/gfx_cmd.h"
#include "game/gfx_cmd_funcs.h"
#include "game/gfx_cmd_globals.h"
#include "game/gfx_globals.h"

void GfxCmd_ResetLists(void)
{
    int i, j;
    for (i = 0; i < g_GfxLayerCount; i++) {
        for (j = 0; j < g_GfxPriorityCount; j++) {
            g_GfxBackLists[i].heads[j].next = 0;
            g_GfxBackLists[i].tails[j] = &g_GfxBackLists[i].heads[j];
            g_GfxLists[i].heads[j].next = 0;
            g_GfxLists[i].tails[j] = &g_GfxLists[i].heads[j];
        }
    }
    g_GfxCmdBufferUsed = 0;
}
