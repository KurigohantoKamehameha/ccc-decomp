#include "game/screen_break.h"
#include "game/screen_break_funcs.h"
#include "game/screen_break_globals.h"

int ScreenBreak_IsDone(void)
{
    return ((unsigned int)(g_ScreenBreak.flags & 0x10) >> 4);
}
