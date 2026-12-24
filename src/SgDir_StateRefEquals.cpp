#include "game/screen_state.h"
#include "game/sg_dir_funcs.h"

bool SgDir_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}
