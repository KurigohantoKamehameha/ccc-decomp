#include "game/staff_roll_funcs.h"

extern "C" int g_StaffRoll;

int StaffRoll_IsDone(void)
{
    if (g_StaffRoll != 0) {
        return 0;
    }
    return 1;
}
