#include "game/event_ui_funcs.h"
#include "game/event_ui_globals.h"

int EventUI_IsReady(void)
{
    if (g_EventUI)
        return EventUI_GetReady((int)g_EventUI);
    return 0;
}
