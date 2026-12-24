#include "game/screen_state.h"
#include "game/event_ui.h"
#include "game/event_ui_funcs.h"

extern "C" const ScreenStateFunc EventUI_UpdateMain_method;
extern "C" const ScreenStateFunc EventUI_UpdateClose_method;

void EventUI_StartClose(EventUI *event)
{
    int result = EventUI_IsState(&event->state, EventUI_UpdateMain_method);
    if (result == 0) {
        return;
    }
    EventUI_SetState(&event->state, EventUI_UpdateClose_method, 0);
}
