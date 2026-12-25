#include "game/use_scope_funcs.h"

extern "C" {
unsigned int UseScope_Matches(int scope, int itemScope)
{
    if (scope == 0) {
        if ((itemScope == 0) || (itemScope == 2)) {
            return 1;
        }
    } else if (scope == 1) {
        if ((itemScope == 1) || (itemScope == 2)) {
            return 1;
        }
    } else if (scope == 2) {
        return 1;
    }
    return 0;
}
}
