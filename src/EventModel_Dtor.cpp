#include "game/funcs.h"
#include "game/event_model.h"
extern "C" char EventModel_vtable[1];
extern "C" void EventModel_ReleasePak(void *);

extern "C" void EventModel_Dtor(struct EventModel *t, int f)
{
    if (t) {
        t->vtable = (void *)EventModel_vtable;
        EventModel_ReleasePak(t);
        Task_Dtor(t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}
