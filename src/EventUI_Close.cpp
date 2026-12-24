#include "game/event_ui_funcs.h"

extern "C" void *g_EventUI;

void EventUI_Close(void)
{
    if (g_EventUI)
        EventUI_StartClose((EventUI *)g_EventUI);
}
