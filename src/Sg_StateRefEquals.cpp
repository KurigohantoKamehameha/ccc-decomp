#include "game/screen_state.h"
#include "game/sg_funcs.h"

bool Sg_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}
