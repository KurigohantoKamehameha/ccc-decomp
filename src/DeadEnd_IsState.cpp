#include "game/screen_state.h"
#include "game/dead_end_funcs.h"

bool DeadEnd_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return DeadEnd_StateRefEquals(state, &copy);
}
