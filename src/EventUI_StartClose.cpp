#include "game/event_ui.h"
#include "game/event_ui_funcs.h"

extern "C" char EventUI_UpdateMain_method[];
extern "C" char EventUI_UpdateClose_method[];
extern "C" int EventUI_IsState(void *, void *);
extern "C" int EventUI_SetState(void *, void *, int);

void EventUI_StartClose(EventUI *event)
{
    int result = EventUI_IsState(((char *)&event->state), (&EventUI_UpdateMain_method));
    if (result == 0) {
        return;
    }
    EventUI_SetState(((char *)&event->state), (&EventUI_UpdateClose_method), 0);
}
