#include "game/event_ui.h"
#include "game/event_ui_funcs.h"
#include "game/mem_funcs.h"
#include "game/event_ui_globals.h"

bool EventUI_Create(void)
{
    if (!g_EventUI) {
        struct EventUI *r = 0;
        struct EventUI *p = (struct EventUI *)Mem_New(0xE0);
        if (p) {
            EventUI_Ctor(p);
            r = p;
        }
        g_EventUI = r;
    }
    return g_EventUI != 0;
}
