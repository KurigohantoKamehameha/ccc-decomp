#include "game/effect_funcs.h"

extern "C" {
unsigned int Effect_NeedsUnitMatrix(int param_1, int param_2)
{
    if ((param_1 == 0x31f9000) && (param_2 == 0x17)) {
        return 1;
    }
    if ((param_1 == 0x325d000) && (param_2 == 0x17)) {
        return 1;
    }
    return 0;
}
}
