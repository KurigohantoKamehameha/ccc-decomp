#include "game/screen_break.h"
#include "game/screen_break_funcs.h"

extern "C" ScreenBreak g_ScreenBreak;

void ScreenBreak_FadeOut(void)
{
    if ((g_ScreenBreak.flags & 0x1) == 0) {
        return;
    }
    g_ScreenBreak.flags = (g_ScreenBreak.flags | 0x8);
    return;
}
