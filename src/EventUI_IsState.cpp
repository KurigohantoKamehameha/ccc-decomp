#include "game/screen_state.h"
#include "game/event_ui_funcs.h"

bool EventUI_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return EventUI_StateRefEquals(state, &copy);
}
