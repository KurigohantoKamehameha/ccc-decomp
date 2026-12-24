#include "game/screen_state.h"
#include "game/event_ui_funcs.h"

extern "C" void EventUI_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    EventUI_SetStateRef(state, &copy, force);
}
