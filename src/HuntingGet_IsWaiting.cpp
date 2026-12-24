#include "game/hunting_get.h"
#include "game/hunting_get_funcs.h"
#include "game/hunting_get_globals.h"

int HuntingGet_IsWaiting(void)
{
    if (g_HuntingGet == 0) {
        return 0x1;
    }
    if (g_HuntingGet->phase != 0xA) {
        return 0;
    }
    return 0x1;
}
