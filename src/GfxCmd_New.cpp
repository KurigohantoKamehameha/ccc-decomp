#include "game/gfx_cmd_funcs.h"
#include "game/gfx_cmd_globals.h"

void *GfxCmd_New(int size)
{
    char *p;
    size = (size + 3) & ~3;
    if (g_GfxCmdBufferUsed + size >= g_GfxCmdBufferSize)
        return 0;
    p = g_GfxCmdBuffer + g_GfxCmdBufferUsed;
    g_GfxCmdBufferUsed += size;
    return p;
}
