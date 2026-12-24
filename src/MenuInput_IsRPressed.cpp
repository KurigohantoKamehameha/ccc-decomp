#include "game/pad.h"
#include "game/menu_input_funcs.h"
#include "game/se_funcs.h"

int MenuInput_IsRPressed(int playSe)
{
    int pressed = g_Pad.btn[7].pressed == 0;
    if (pressed != 0 && (playSe & 0xFF)) {
        Se_Play(6);
    }
    return pressed;
}
