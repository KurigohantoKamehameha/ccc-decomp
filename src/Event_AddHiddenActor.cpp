#include "game/event.h"
#include "game/actor.h"
#include "game/event_funcs.h"

void Event_AddHiddenActor(Event *p0, Actor *p1)
{
    if ((p0->hiddenActorCount < 20) == 0) {
        return;
    }
    p0->hiddenActors[p0->hiddenActorCount] = p1->kind;
    p0->hiddenActorCount = (p0->hiddenActorCount + 1);
    return;
}
