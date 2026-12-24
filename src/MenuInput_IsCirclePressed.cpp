#include "game/pad.h"
#include "game/menu_input_funcs.h"
#include "game/se_funcs.h"

int MenuInput_IsCirclePressed(int se)
{
    if ((((unsigned int)g_Pad.btn[9].pressed < 1) & 0xFF) == 0) {
        return 0;
    }
    Se_Play(se);
    return 1;
}
