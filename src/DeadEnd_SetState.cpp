#include "game/screen_state.h"
#include "game/dead_end_funcs.h"

extern "C" void DeadEnd_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    DeadEnd_SetStateRef(state, &copy, force);
}
