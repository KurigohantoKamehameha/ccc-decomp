#include "game/mob.h"
#include "game/event_model.h"

extern "C" {
void EventModel_RequestPak(EventModel *);
int EventModel_IsPakReady(EventModel *);
void EventModel_FreePak(EventModel *);
void Mob_Update(Mob *);
void Mob_UpdateParts(int, int, int, int);

void EventModel_Update(EventModel *s)
{
    switch (s->state) {
    case 0:
        break;
    case 1:
        EventModel_RequestPak(s);
        s->state = 2;
        break;
    case 2:
        if (EventModel_IsPakReady(s))
            s->state = 0;
        break;
    case 3:
        Mob_Update(((Mob *)s->obj));
        Mob_UpdateParts((int)(((Mob *)s->obj)->layout), 0, 0, 0);
        break;
    case 4:
        EventModel_FreePak(s);
        break;
    }
}
}
