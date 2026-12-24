#include "game/event_ui_funcs.h"

extern "C" void *g_EventUI;

int EventUI_IsReady(void)
{
    if (g_EventUI)
        return EventUI_GetReady((int)g_EventUI);
    return 0;
}
