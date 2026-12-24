#include "game/screen_state.h"
#include "game/svt_select_funcs.h"

extern "C" void SvtSelect_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    SvtSelect_SetStateRef(state, &copy, force);
}
