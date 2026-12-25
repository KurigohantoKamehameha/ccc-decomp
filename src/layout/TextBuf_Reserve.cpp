#include "game/text_buf_funcs.h"
#include "game/gfx_cmd_globals.h"

char *TextBuf_Reserve(int n)
{
    n = (n + 3) & ~3;
    if (g_GfxCmdBufferUsed + n < g_GfxCmdBufferSize)
        return g_GfxCmdBuffer + g_GfxCmdBufferUsed;
    return 0;
}
