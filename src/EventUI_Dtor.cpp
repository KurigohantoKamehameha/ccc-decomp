#include "game/funcs.h"
#include "game/layout.h"
#include "game/event_ui.h"
extern "C" char EventUI_vtable[1];
extern "C" void EventUIState_Dtor(void *, int);

extern "C" void EventUI_Dtor(struct EventUI *event, int f)
{
    if (event) {
        event->vtable = EventUI_vtable;
        EventUIState_Dtor(((char *)&event->state), 2);
        Layout_Delete((int)(&event->layout), 2);
        Task_Dtor(event, 0);
        if (f & 1)
            Mem_Free(event);
    }
}
