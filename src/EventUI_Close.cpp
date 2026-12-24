#include "game/event_ui_funcs.h"
#include "game/event_ui_globals.h"

void EventUI_Close(void)
{
    if (g_EventUI)
        EventUI_StartClose((EventUI *)g_EventUI);
}
