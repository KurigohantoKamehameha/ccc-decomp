#include "game/event_ui_funcs.h"

extern "C" void *g_EventUI;

int EventUI_IsFinished(void)
{
    if (g_EventUI)
        return EventUI_GetFinished((EventUI *)g_EventUI);
    return 0;
}
