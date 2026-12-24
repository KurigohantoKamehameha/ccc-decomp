#include "game/tutorial_funcs.h"

extern "C" int g_Tutorial;

int Tutorial_IsOpen(void)
{
    return g_Tutorial != 0;
}
