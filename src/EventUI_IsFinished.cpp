#include "game/event_ui_funcs.h"
#include "game/event_ui_globals.h"

int EventUI_IsFinished(void)
{
    if (g_EventUI)
        return EventUI_GetFinished((EventUI *)g_EventUI);
    return 0;
}
