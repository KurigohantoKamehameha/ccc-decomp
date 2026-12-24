#include "game/screen_state.h"
#include "game/name_entry_funcs.h"

bool NameEntry_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return NameEntry_StateRefEquals(state, &copy);
}
