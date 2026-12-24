#include "game/staff_roll.h"

extern "C" char StaffRoll_LoadAssets_method[];
extern "C" int StaffRoll_SetState(void *, void *, int);

extern "C" int StaffRoll_LoadPack(StaffRoll *roll)
{
    int result = StaffRoll_SetState(((char *)&roll->state), (&StaffRoll_LoadAssets_method), 0);
    return result;
}
