#include "game/day_end.h"

extern "C" void DayEnd_SetPhase(DayEnd *dayEnd, int x)
{
    dayEnd->phase = x;
}
