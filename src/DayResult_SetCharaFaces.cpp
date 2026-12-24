#include "game/day_result.h"
#include "game/mob.h"
#include "game/day_result_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"
#include "game/day_result_globals.h"

extern "C" {

void DayResult_SetCharaFaces(DayResult *dayResult)
{
    int a = -1;
    int b = -1;
    int p;
    DayResult_GetCharaFaces(dayResult, (unsigned int *)&a, (unsigned int *)&b);
    if (a != -1) {
        p = Mob_FindPart((Script *)(int)(((Mob *)dayResult->mob)->layout), D_08A294BC[1]);
        if (p != -1)
            Mob_SetPartImage((Script *)(int)(((Mob *)dayResult->mob)->layout), p, 0, a);
    }
    if (b != -1) {
        p = Mob_FindPart((Script *)(int)(((Mob *)dayResult->mob)->layout), D_08A294BC[0]);
        if (p != -1)
            Mob_SetPartImage((Script *)(int)(((Mob *)dayResult->mob)->layout), p, 0, b);
    }
}
}
