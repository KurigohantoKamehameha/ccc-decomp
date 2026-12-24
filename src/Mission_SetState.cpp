#include "game/screen_state.h"
#include "game/mission_funcs.h"

extern "C" void Mission_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    Mission_SetStateRef(state, &copy, force);
}
