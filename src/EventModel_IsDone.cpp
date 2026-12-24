#include "game/event_model.h"
#include "game/event_model_funcs.h"

struct S2;

struct S2 {
    int flags;
};

int EventModel_IsDone(EventModel *eventModel)
{
    if (eventModel->state != 0x3) {
        return 0;
    }
    if ((((S2 *)eventModel->obj)->flags & 0x2) == 0) {
        return 0;
    }
    return 0x1;
}
