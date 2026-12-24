#include "game/event_model.h"
#include "game/event_model_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
#include "game/event_model_globals.h"

void EventModel_Dtor(EventModel *eventModel, int f)
{
    if (eventModel) {
        eventModel->vtable = (void *)EventModel_vtable;
        EventModel_ReleasePak(eventModel);
        Task_Dtor((Task *)eventModel, 0);
        if (f & 1)
            Mem_Free(eventModel);
    }
}
