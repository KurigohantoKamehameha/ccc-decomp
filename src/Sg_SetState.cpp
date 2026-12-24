#include "game/screen_state.h"
#include "game/sg_funcs.h"

extern "C" void Sg_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    Sg_SetStateRef(state, &copy, force);
}
