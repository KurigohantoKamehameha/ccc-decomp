#include "game/event_ui_funcs.h"
#include "game/event_ui_globals.h"

void EventUI_Open(int p0, int p1)
{
    if (g_EventUI == 0) {
        return;
    }
    EventUI_StartOpen((EventUI *)g_EventUI, p0, p1, p1);
}
