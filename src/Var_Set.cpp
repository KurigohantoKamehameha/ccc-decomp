#include "game/var_funcs.h"

extern "C" {
void Var_Set(int param_1, unsigned int param_2)
{
    *(unsigned int *)(param_1 * 4 + 0x8b2924c) = param_2;
    return;
}
}
