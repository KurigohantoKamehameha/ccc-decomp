#include "game/screen_state.h"
#include "game/osioki_funcs.h"

bool Osioki_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return Osioki_StateRefEquals(state, &copy);
}
