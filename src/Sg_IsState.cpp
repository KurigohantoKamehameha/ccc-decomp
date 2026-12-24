#include "game/screen_state.h"
#include "game/sg_funcs.h"

bool Sg_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return Sg_StateRefEquals(state, &copy);
}
