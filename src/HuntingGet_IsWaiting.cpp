#include "game/hunting_get.h"

extern "C" HuntingGet *g_HuntingGet;

extern "C" int HuntingGet_IsWaiting(void)
{
    if (g_HuntingGet == 0) {
        return 0x1;
    }
    if (g_HuntingGet->phase != 0xA) {
        return 0;
    }
    return 0x1;
}
