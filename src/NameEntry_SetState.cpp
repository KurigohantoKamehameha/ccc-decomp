#include "game/screen_state.h"
#include "game/name_entry_funcs.h"

extern "C" void NameEntry_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    NameEntry_SetStateRef(state, &copy, force);
}
