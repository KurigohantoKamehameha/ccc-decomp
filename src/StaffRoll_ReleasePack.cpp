#include "game/staff_roll.h"
#include "game/staff_roll_funcs.h"

extern "C" char StaffRoll_Finish_method[];
extern "C" int StaffRoll_SetState(void *, void *, int);

int StaffRoll_ReleasePack(StaffRoll *roll)
{
    int result = StaffRoll_SetState(((char *)&roll->state), (&StaffRoll_Finish_method), 0);
    return result;
}
