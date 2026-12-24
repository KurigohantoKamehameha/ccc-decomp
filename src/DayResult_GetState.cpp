#include "game/day_result.h"
#include "game/day_result_funcs.h"
#include "game/day_result_globals.h"

int DayResult_GetState(void)
{
    if (g_DayResult == 0) {
        return 0;
    }
    return (g_DayResult->animFlags & 0x3);
}
