#include "game/hunting_get.h"
#include "game/hunting_get_funcs.h"
#include "game/hunting_get_globals.h"

void HuntingGet_SetFlag2(void)
{
    if (g_HuntingGet == 0) {
        return;
    }
    g_HuntingGet->flags = (g_HuntingGet->flags | 0x2);
    return;
}
