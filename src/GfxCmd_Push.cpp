#include "game/gfx_cmd.h"
#include "game/gfx_cmd_funcs.h"
#include "game/libc_funcs.h"

extern "C" GfxCmdList *g_GfxBackLists;
extern "C" GfxCmdList *g_GfxLists;

int GfxCmd_Push(GfxCmd *gfxCmd, int layer, int pri)
{
    if (pri < 0) {
        int i = abs(pri);
        g_GfxBackLists[layer].tails[i]->next = gfxCmd;
        gfxCmd->next = 0;
        g_GfxBackLists[layer].tails[i] = gfxCmd;
    } else {
        g_GfxLists[layer].tails[pri]->next = gfxCmd;
        gfxCmd->next = 0;
        g_GfxLists[layer].tails[pri] = gfxCmd;
    }
    return 1;
}
