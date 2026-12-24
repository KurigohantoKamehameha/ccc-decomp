#include "game/staff_roll.h"

extern "C" char StaffRoll_Finish_method[];
extern "C" int StaffRoll_SetState(void *, void *, int);

extern "C" int StaffRoll_ReleasePack(StaffRoll *roll)
{
    int result = StaffRoll_SetState(((char *)&roll->state), (&StaffRoll_Finish_method), 0);
    return result;
}
