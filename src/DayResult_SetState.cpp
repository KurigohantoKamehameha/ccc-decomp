#include "game/day_result.h"

extern "C" void DayResult_SetState(DayResult *p0, int p1)
{
    p0->nextState = p1;
    p0->step = 0;
    p0->state = 0;
}
