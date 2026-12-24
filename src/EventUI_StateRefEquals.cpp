#include "game/screen_state.h"
#include "game/event_ui_funcs.h"

bool EventUI_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}
