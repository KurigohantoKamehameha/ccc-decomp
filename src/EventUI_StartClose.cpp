#include "game/event_ui.h"

extern "C" char EventUI_UpdateMain_method[];
extern "C" char EventUI_UpdateClose_method[];
extern "C" int EventUI_IsState(void *, void*);
extern "C" int EventUI_SetState(void *, void*, int);
extern "C" void EventUI_StartClose(EventUI *p0)
{
    int result = EventUI_IsState(((char *)&p0->state), (&EventUI_UpdateMain_method));
    if (result == 0) {
        return;
    }
    EventUI_SetState(((char *)&p0->state), (&EventUI_UpdateClose_method), 0);
}
