#include "game/at3_funcs.h"

int At3_IsValidChannel(int i)
{
    if (i >= 0 && i < 2)
        return 1;
    return 0;
}
