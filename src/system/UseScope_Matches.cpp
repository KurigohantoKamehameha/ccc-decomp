#include "game/use_scope_funcs.h"

extern "C" {
unsigned int UseScope_Matches(int param_1, int param_2)
{
    if (param_1 == 0) {
        if ((param_2 == 0) || (param_2 == 2)) {
            return 1;
        }
    } else if (param_1 == 1) {
        if ((param_2 == 1) || (param_2 == 2)) {
            return 1;
        }
    } else if (param_1 == 2) {
        return 1;
    }
    return 0;
}
}
