#include "game/screen_break.h"

extern "C" ScreenBreak g_ScreenBreak;

extern "C" int ScreenBreak_IsDone(void)
{
    return ((unsigned int)(g_ScreenBreak.flags & 0x10) >> 4);
}
