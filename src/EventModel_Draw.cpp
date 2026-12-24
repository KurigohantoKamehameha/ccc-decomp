#include "game/event_model.h"
#include "game/event_model_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"

struct B {
    int x;
    void *p;
};

void EventModel_Draw(EventModel *eventModel)
{
    if (eventModel->state == 3)
        Mob_Draw((Script *)(((struct B *)eventModel->obj)->p), 0.0f, 0.0f, 0);
}
