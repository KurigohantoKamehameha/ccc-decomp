#include "game/screen_state.h"
#include "game/dead_end_funcs.h"

bool DeadEnd_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}
