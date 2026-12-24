#include "game/battle_funcs.h"

extern "C" {
unsigned int Battle_GetActionTime(unsigned int param_1, unsigned int *param_2)
{
    int new_var;
    new_var = 0;
    switch (param_1) {
    case 9:
        return *param_2;

    case 10:
        return param_2[1];

    case 0xb:
        return param_2[2];

    case 0xc:
        return param_2[3];

    case 0xd:
        return param_2[4];

    case 0xe:
        return param_2[5];

    case 0xf:
        return param_2[6];

    case 0x10:
        return param_2[7];

    case 0x11:
        return param_2[8];

    default:
        return new_var;
    }
}
}
