#include "game/screen_state.h"
#include "game/advice_funcs.h"

bool Advice_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}
