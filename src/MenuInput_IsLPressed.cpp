#include "game/pad.h"
#include "game/menu_input_funcs.h"
#include "game/se_funcs.h"

int MenuInput_IsLPressed(int playSe)
{
    int pressed = g_Pad.btn[6].pressed == 0;
    if (pressed != 0 && (playSe & 0xFF)) {
        Se_Play(6);
    }
    return pressed;
}
