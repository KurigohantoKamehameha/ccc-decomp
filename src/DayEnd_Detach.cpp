#include "game/day_end.h"
#include "game/day_end_funcs.h"
#include "game/day_end_globals.h"

void DayEnd_Detach(void)
{
    if (g_DayEnd) {
        g_DayEnd->done = 1;
        g_DayEnd = 0;
    }
}
