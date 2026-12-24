#include "game/day_end.h"
#include "game/day_end_funcs.h"

void DayEnd_SetDone(DayEnd *dayEnd)
{
    dayEnd->finished = 1;
}
