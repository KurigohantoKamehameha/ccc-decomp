#include "game/menu_input_funcs.h"

extern "C" {
#define true 1

unsigned char MenuInput_IsLeftRightShoulderPressed(unsigned char param_1)
{
    int iVar1;

    iVar1 = MenuInput_IsLeftRightPressed(param_1);
    if (iVar1 == 1) {
        return true;
    }
    iVar1 = MenuInput_IsLPressed(param_1);
    if (iVar1 == 1) {
        return true;
    }
    iVar1 = MenuInput_IsRPressed(param_1);
    return iVar1 == 1;
}
}
