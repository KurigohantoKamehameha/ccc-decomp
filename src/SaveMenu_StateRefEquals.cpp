#include "game/screen_state.h"
#include "game/save_menu_funcs.h"

bool SaveMenu_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}
