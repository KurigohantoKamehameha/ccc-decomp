#include "game/var_funcs.h"

extern "C" {
unsigned int Var_Get(int param_1)
{
    return *(unsigned int *)(param_1 * 4 + 0x8b2924c);
}
}
