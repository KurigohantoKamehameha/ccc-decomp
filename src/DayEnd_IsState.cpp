#include "game/screen_state.h"
#include "game/day_end_funcs.h"

bool DayEnd_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return DayEnd_StateRefEquals(state, &copy);
}
