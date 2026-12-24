#include "game/mob.h"
#include "game/event_model.h"

extern "C" {
void EventModel_RequestPak(EventModel *);
int EventModel_IsPakReady(EventModel *);
void EventModel_FreePak(EventModel *);
void Mob_Update(Mob *);
void Mob_UpdateParts(int, int, int, int);

void EventModel_Update(EventModel *eventModel)
{
    switch (eventModel->state) {
    case 0:
        break;
    case 1:
        EventModel_RequestPak(eventModel);
        eventModel->state = 2;
        break;
    case 2:
        if (EventModel_IsPakReady(eventModel))
            eventModel->state = 0;
        break;
    case 3:
        Mob_Update(((Mob *)eventModel->obj));
        Mob_UpdateParts((int)(((Mob *)eventModel->obj)->layout), 0, 0, 0);
        break;
    case 4:
        EventModel_FreePak(eventModel);
        break;
    }
}
}
