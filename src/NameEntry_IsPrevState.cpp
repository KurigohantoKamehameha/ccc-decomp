#include "game/screen_state.h"
#include "game/name_entry_funcs.h"

bool NameEntry_IsPrevState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return NameEntry_PrevStateRefEquals(state, &copy);
}
