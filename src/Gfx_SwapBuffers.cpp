#include "game/gfx_funcs.h"
#include "game/psp_funcs.h"
#include "game/frame_globals.h"

extern "C" {

void Gfx_SwapBuffers(void)
{
    sceGuSwapBuffers();
    g_FrameIndex++;
}
}
