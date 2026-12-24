#include "game/screen_break.h"
#include "game/screen_fx_funcs.h"

extern "C" ScreenBreak g_ScreenBreak;

void ScreenFx_Stop(void)
{
    g_ScreenBreak.flags = 0;
    g_ScreenBreak.flags |= 0x10;
}
