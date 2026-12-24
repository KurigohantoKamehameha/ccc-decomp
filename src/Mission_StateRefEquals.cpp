#include "game/screen_state.h"
#include "game/mission_funcs.h"

bool Mission_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}
