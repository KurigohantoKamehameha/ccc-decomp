#include "game/day_end.h"

extern "C" DayEnd *g_DayEnd;

extern "C" void DayEnd_Detach(void)
{
    if (g_DayEnd) {
        g_DayEnd->done = 1;
        g_DayEnd = 0;
    }
}
