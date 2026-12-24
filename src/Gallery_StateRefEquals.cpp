#include "game/screen_state.h"
#include "game/gallery_funcs.h"

bool Gallery_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}
