#include "game/day_result.h"

extern "C" void DayResult_SetState(DayResult *dayResult, int p1)
{
    dayResult->nextState = p1;
    dayResult->step = 0;
    dayResult->state = 0;
}
