#include "game/screen_state.h"
#include "game/advice_funcs.h"

bool Advice_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return Advice_StateRefEquals(state, &copy);
}
