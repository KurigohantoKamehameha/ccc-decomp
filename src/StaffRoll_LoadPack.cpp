#include "game/screen_state.h"
#include "game/staff_roll.h"
#include "game/staff_roll_funcs.h"

extern "C" const ScreenStateFunc StaffRoll_LoadAssets_method;

void StaffRoll_LoadPack(StaffRoll *roll)
{
    StaffRoll_SetState(&roll->state, StaffRoll_LoadAssets_method, 0);
}
