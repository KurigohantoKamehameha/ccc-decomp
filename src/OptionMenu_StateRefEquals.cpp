#include "game/screen_state.h"
#include "game/option_menu_funcs.h"

bool OptionMenu_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}
