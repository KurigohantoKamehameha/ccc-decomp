#include "game/event_ui.h"

extern "C" char EventUI_Unload_method[];
extern "C" int EventUI_SetState(void*, void*, int);
extern "C" void EventUI_UpdateClose(EventUI *p0)
{
    if (!(p0->state.phase != 0)) {
        EventUI_SetState(((char *)&p0->state), (&EventUI_Unload_method), 0);
    }
}
