#include "game/screen_state.h"
#include "game/osioki_funcs.h"

bool Osioki_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}
