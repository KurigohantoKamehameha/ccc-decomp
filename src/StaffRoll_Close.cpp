#include "game/staff_roll.h"
#include "game/staff_roll_funcs.h"
#include "game/staff_roll_globals.h"

void StaffRoll_Close(void)
{
    if (g_StaffRoll) {
        g_StaffRoll->done = 1;
        g_StaffRoll = 0;
    }
}
