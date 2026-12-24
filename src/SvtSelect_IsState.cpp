#include "game/screen_state.h"
#include "game/svt_select_funcs.h"

bool SvtSelect_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return SvtSelect_StateRefEquals(state, &copy);
}
