#include "game/staff_roll_funcs.h"
#include "game/staff_roll_globals.h"

int StaffRoll_IsDone(void)
{
    if (g_StaffRoll != 0) {
        return 0;
    }
    return 1;
}
