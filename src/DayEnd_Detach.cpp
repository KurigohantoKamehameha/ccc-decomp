#include "game/day_end.h"
#include "game/day_end_funcs.h"

extern "C" DayEnd *g_DayEnd;

void DayEnd_Detach(void)
{
    if (g_DayEnd) {
        g_DayEnd->done = 1;
        g_DayEnd = 0;
    }
}
