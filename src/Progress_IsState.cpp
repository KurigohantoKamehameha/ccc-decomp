#include "game/screen_state.h"
#include "game/progress_funcs.h"

bool Progress_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return Progress_StateRefEquals(state, &copy);
}
