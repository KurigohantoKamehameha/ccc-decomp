#include "game/staff_roll.h"

extern "C" StaffRoll *g_StaffRoll;

extern "C" void StaffRoll_Close(void)
{
    if (g_StaffRoll) {
        g_StaffRoll->done = 1;
        g_StaffRoll = 0;
    }
}
