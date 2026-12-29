#include "game/menu_input_funcs.h"

extern "C" {

bool MenuInput_IsUpDownPressed(void)
{
    bool r = true;
    if (MenuInput_IsUpPressed(1) == 1) {
        return r;
    }
    return MenuInput_IsDownPressed(1);
}
}
