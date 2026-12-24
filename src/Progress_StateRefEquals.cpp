#include "game/screen_state.h"
#include "game/progress_funcs.h"

bool Progress_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}
