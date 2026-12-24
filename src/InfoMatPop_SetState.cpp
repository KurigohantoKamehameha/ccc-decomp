#include "game/screen_state.h"
#include "game/info_mat_pop_funcs.h"

extern "C" void InfoMatPop_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    InfoMatPop_SetStateRef(state, &copy, force);
}
