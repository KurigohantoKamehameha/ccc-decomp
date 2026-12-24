#include "game/hunting_get_funcs.h"
#include "game/hunting_get_globals.h"

int HuntingGet_IsOpen(void)
{
    return g_HuntingGet != 0;
}
