#include "game/screen_state.h"
#include "game/osioki_funcs.h"

extern "C" void Osioki_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    Osioki_SetStateRef(state, &copy, force);
}
