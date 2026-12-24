#include "game/at3_funcs.h"

extern "C" int g_At3States[];

int At3_GetState(int i)
{
    return g_At3States[i];
}
