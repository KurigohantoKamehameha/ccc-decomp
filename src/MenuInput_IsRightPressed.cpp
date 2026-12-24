#include "game/pad.h"
#include "game/menu_input_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"

int MenuInput_IsRightPressed(int playSe)
{
    int pressed = g_Pad.btn[3].pressed == 0;
    if (pressed != 0 && (playSe & 0xFF)) {
        Se_Play(SE_CURSOR);
    }
    return pressed;
}
