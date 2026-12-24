#include "game/day_end_funcs.h"
#include "game/day_end_globals.h"

int DayEnd_IsDone(void)
{
    return (*(unsigned int *)&g_DayEnd) < 1;
}
