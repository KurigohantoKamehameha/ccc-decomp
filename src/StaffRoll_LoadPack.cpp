#include "game/staff_roll.h"
#include "game/staff_roll_funcs.h"

extern "C" char StaffRoll_LoadAssets_method[];
extern "C" int StaffRoll_SetState(void *, void *, int);

int StaffRoll_LoadPack(StaffRoll *roll)
{
    int result = StaffRoll_SetState(((char *)&roll->state), (&StaffRoll_LoadAssets_method), 0);
    return result;
}
