#include "game/event_model.h"

struct B {
    int x;
    void *p;
};

extern "C" void Mob_Draw(void *, float, float, int);

extern "C" void EventModel_Draw(EventModel *eventModel)
{
    if (eventModel->state == 3)
        Mob_Draw(((struct B *)eventModel->obj)->p, 0.0f, 0.0f, 0);
}
