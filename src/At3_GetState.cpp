#include "game/at3_funcs.h"

extern "C" int g_At3States[];

int At3_GetState(int i, int arg1, int arg2, int arg3)
{
    return g_At3States[i];
}
