#include "game/funcs.h"
#include "game/event_model.h"
extern "C" char EventModel_vtable[1];
extern "C" void EventModel_ReleasePak(void *);

extern "C" void EventModel_Dtor(EventModel *eventModel, int f)
{
    if (eventModel) {
        eventModel->vtable = (void *)EventModel_vtable;
        EventModel_ReleasePak(eventModel);
        Task_Dtor(eventModel, 0);
        if (f & 1)
            Mem_Free(eventModel);
    }
}
