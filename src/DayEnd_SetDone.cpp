#include "game/day_end.h"

extern "C" void DayEnd_SetDone(DayEnd *dayEnd)
{
    dayEnd->finished = 1;
}
