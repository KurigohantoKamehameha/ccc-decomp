#include "game/screen_state.h"
#include "game/status_menu_funcs.h"

bool StatusMenu_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}
