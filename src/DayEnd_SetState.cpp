#include "game/screen_state.h"
#include "game/day_end_funcs.h"

extern "C" void DayEnd_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    DayEnd_SetStateRef(state, &copy, force);
}
