#include "game/screen_state.h"
#include "game/name_entry_funcs.h"

bool NameEntry_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}
