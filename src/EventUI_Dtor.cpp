#include "game/funcs.h"
#include "game/layout.h"
#include "game/event_ui.h"
extern "C" char EventUI_vtable[1];
extern "C" void EventUIState_Dtor(void *, int);
extern "C" void EventUI_Dtor(struct EventUI *t, int f)
{
    if (t) {
        t->vtable = EventUI_vtable;
        EventUIState_Dtor(((char *)&t->state), 2);
        Layout_Delete((int)(&t->layout), 2);
        List_Release(t, 0);
        if (f & 1) Mem_Free(t);
    }
}
