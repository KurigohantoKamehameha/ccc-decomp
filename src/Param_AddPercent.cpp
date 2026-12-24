#include "game/param_funcs.h"

int Param_AddPercent(int a, int b, int c, bool arg3)
{
    if (c != -1 && b == 1)
        a = (int)((float)(a * (c + 100)) / 100.0f);
    return a;
}
