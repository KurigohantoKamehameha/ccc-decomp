#include "game/screen_state.h"
#include "game/advice_funcs.h"

extern "C" void Advice_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    Advice_SetStateRef(state, &copy, force);
}
