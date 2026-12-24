#include "game/battle_funcs.h"

extern "C" {
int Battle_IsThirdInChain(int arg0, int arg1)
{
    int new_var;
    int var_a0;
    var_a0 = (*((int *)(((signed char *)(arg0 + (arg1 * 0x10C))) + 0x1D4))) - 1;
    new_var = 0;
    if (var_a0 < new_var) {
        var_a0 = new_var;
    }
    return (var_a0 % 3) >= 2;
}
}
