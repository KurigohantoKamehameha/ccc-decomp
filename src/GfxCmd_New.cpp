#include "game/gfx_cmd_funcs.h"

extern "C" int g_GfxCmdBufferUsed;
extern "C" int g_GfxCmdBufferSize;
extern "C" char *g_GfxCmdBuffer;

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
