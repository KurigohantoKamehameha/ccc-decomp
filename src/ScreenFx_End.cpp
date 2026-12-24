#include "game/screen_buffers.h"
#include "game/psp_funcs.h"
#include "game/screen_fx_funcs.h"
#include "game/screen_fx_globals.h"

void ScreenFx_End(ScreenBuffers *screenBuffers)
{
    sceGuDrawBufferList((void *)g_GuPixelFormat, (int *)screenBuffers->frame, 0x200);
    sceGuSetAllStatus(screenBuffers->allStatus);
    sceGuColor(0);
}
