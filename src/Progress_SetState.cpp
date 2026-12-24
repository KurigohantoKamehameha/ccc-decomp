#include "game/screen_state.h"
#include "game/progress_funcs.h"

extern "C" void Progress_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    Progress_SetStateRef(state, &copy, force);
}
