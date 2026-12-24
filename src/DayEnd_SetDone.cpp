#include "game/day_end.h"

extern "C" void DayEnd_SetDone(DayEnd *s)
{
    s->finished = 1;
}
