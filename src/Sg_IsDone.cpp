#include "game/sg_funcs.h"

extern "C" unsigned int g_Sg;

int Sg_IsDone(void)
{
    return g_Sg < 1;
}
