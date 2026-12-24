#include "game/hunting_get_funcs.h"

extern "C" int g_HuntingGet;

int HuntingGet_IsOpen(void)
{
    return g_HuntingGet != 0;
}
