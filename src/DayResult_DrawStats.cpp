#include "game/day_result.h"
#include "game/day_result_funcs.h"
#include "game/var_funcs.h"

extern "C" {
extern char D_089BC57C[1], D_089BC58C[1], D_089BC59C[1], D_089BC5AC[1];

void DayResult_DrawStats(DayResult *dayResult)
{
    int v;
    v = DayResult_GetStatColor(dayResult, 0x34);
    DayResult_DrawTextAtPart(dayResult, dayResult->mob, 0, 0, D_089BC57C, Var_Get(0x34), v);
    v = DayResult_GetStatColor(dayResult, 0x35);
    DayResult_DrawTextAtPart(dayResult, dayResult->mob, 0, 0, D_089BC58C, Var_Get(0x35), v);
    v = DayResult_GetStatColor(dayResult, 0x32);
    DayResult_DrawTextAtPart(dayResult, dayResult->mob, 0, 0, D_089BC59C, Var_Get(0x32), v);
    v = DayResult_GetStatColor(dayResult, 0x33);
    DayResult_DrawTextAtPart(dayResult, dayResult->mob, 0, 0, D_089BC5AC, Var_Get(0x33), v);
}
}
