#include "game/event_ui.h"
#include "game/event_ui_funcs.h"

extern "C" char EventUI_Unload_method[];
extern "C" int EventUI_SetState(void *, void *, int);

void EventUI_UpdateClose(EventUI *event)
{
    if (!(event->state.phase != 0)) {
        EventUI_SetState(((char *)&event->state), (&EventUI_Unload_method), 0);
    }
}
