#include "game/beginning_funcs.h"

extern "C" int g_Beginning;

int Beginning_IsOpen(void)
{
    return g_Beginning != 0;
}
