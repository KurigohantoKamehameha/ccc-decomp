#include "game/screen_state.h"
#include "game/mission_funcs.h"

bool Mission_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return Mission_StateRefEquals(state, &copy);
}
