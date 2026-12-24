#include "game/pad.h"

extern "C" int Se_Play(int, Pad *);

extern "C" int MenuInput_IsRPressed(int playSe)
{
    int pressed = g_Pad.btn[7].pressed == 0;
    if (pressed != 0 && (playSe & 0xFF)) {
        Se_Play(6, &g_Pad);
    }
    return pressed;
}
