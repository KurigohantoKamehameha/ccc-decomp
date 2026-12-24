#include "game/screen_state.h"
#include "game/event_ui.h"
#include "game/event_ui_funcs.h"

extern "C" const ScreenStateFunc EventUI_Unload_method;

void EventUI_UpdateClose(EventUI *event)
{
    if (!(event->state.phase != 0)) {
        EventUI_SetState(&event->state, EventUI_Unload_method, 0);
    }
}
