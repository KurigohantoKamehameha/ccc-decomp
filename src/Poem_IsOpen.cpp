#include "game/poem_funcs.h"

extern "C" int g_PoemCurrent;

int Poem_IsOpen(void)
{
    return g_PoemCurrent != 0;
}
