#include "game/screen_state.h"
#include "game/svt_select_funcs.h"

bool SvtSelect_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}
