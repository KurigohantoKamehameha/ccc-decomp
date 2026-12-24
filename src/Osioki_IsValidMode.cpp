#include "game/osioki_funcs.h"

int Osioki_IsValidMode(int p0)
{
    if (p0 < 0) {
        return 0;
    }
    if ((p0 < 15) == 0) {
        return 0;
    }
    return 1;
}
