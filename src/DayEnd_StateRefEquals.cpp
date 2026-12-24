#include "game/screen_state.h"
#include "game/day_end_funcs.h"

bool DayEnd_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}
