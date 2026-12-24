#include "game/day_result_funcs.h"
#include "game/var_funcs.h"

extern "C" {
unsigned int DayResult_GetStatColor(DayResult *dayResult, int p1)
{
    unsigned int r = 0xFFFFFFFF;
    switch (p1) {
    case 0x32:
        if (Var_Get(0x32) == 100)
            r = 0xFF8CFFFF;
        else
            r = Var_Get(0x32) ? 0xFFFFFFFF : 0xFF969696;
        break;
    case 0x33:
        if (Var_Get(0x33) == 100)
            r = 0xFF8CFFFF;
        else
            r = Var_Get(0x33) ? 0xFFFFFFFF : 0xFF969696;
        break;
    case 0x34:
        if (Var_Get(0x34) == 100)
            r = 0xFF8CFFFF;
        else
            r = Var_Get(0x34) ? 0xFFFFFFFF : 0xFF969696;
        break;
    case 0x35:
        if (Var_Get(0x35) == 100)
            r = 0xFF8CFFFF;
        else
            r = Var_Get(0x35) ? 0xFFFFFFFF : 0xFF969696;
        break;
    }
    return r;
}
}
