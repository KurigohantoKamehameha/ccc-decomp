#include "game/staff_roll.h"
#include "game/staff_roll_funcs.h"

extern "C" StaffRoll *g_StaffRoll;

void StaffRoll_Close(void)
{
    if (g_StaffRoll) {
        g_StaffRoll->done = 1;
        g_StaffRoll = 0;
    }
}
