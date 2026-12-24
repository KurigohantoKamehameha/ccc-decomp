#include "game/screen_state.h"
#include "game/staff_roll_funcs.h"

extern "C" void StaffRoll_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    StaffRoll_SetStateRef(state, &copy, force);
}
