#include "game/hunting_get.h"
#include "game/hunting_get_funcs.h"

extern "C" HuntingGet *g_HuntingGet;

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
