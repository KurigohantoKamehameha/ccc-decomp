#include "game/pad.h"

extern "C" int Se_Play(int, Pad *);

extern "C" int MenuInput_IsUpPressed(int playSe)
{
    int pressed = g_Pad.btn[2].pressed == 0;
    if (pressed != 0 && (playSe & 0xFF)) {
        Se_Play(2, &g_Pad);
    }
    return pressed;
}
