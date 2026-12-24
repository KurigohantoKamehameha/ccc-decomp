#include "game/screen_state.h"
#include "game/shop_funcs.h"

bool Shop_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}
