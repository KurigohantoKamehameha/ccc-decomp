#include "game/funcs.h"
#include "game/event_ui.h"
extern "C" struct EventUI *g_EventUI;
extern "C" void EventUI_Ctor(struct EventUI *);

extern "C" bool EventUI_Create(void)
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
