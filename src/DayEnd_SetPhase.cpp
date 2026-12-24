#include "game/day_end.h"

extern "C" void DayEnd_SetPhase(DayEnd *s, int x)
{
    s->phase = x;
}
