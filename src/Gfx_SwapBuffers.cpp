#include "game/gfx_funcs.h"
#include "game/psp_funcs.h"

extern "C" {
extern int g_FrameIndex;

void Gfx_SwapBuffers(void)
{
    sceGuSwapBuffers();
    g_FrameIndex++;
}
}
