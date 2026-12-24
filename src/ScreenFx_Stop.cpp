#include "game/screen_break.h"

extern "C" ScreenBreak g_ScreenBreak;

extern "C" void ScreenFx_Stop(void) {
    g_ScreenBreak.flags = 0;
    g_ScreenBreak.flags |= 0x10;
}
