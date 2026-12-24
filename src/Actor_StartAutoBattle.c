#include "game/actor.h"

extern Actor *Actor_FindNearestByLevel(Actor *, void *, int, void *);
extern int Day_GetRound(void);
extern void Field_PlayEncounterEffect(Actor *, Actor *);
int Actor_StartAutoBattle(Actor *actor)
{
    Actor *target = Actor_FindNearestByLevel(actor, 0, -1, 0);
    if (target) {
        unsigned int flag = 0x80000000u;
        int duration;
        actor->flags |= flag;
        if (actor->partner) {
            actor->partner->flags |= flag;
            actor->partner->targetActor = target;
        }
        duration = 30;
        if (Day_GetRound() == 4)
            duration = 90;
        actor->timer = duration;
        actor->targetActor = target;
        unsigned int flags = target->flags;
        target->targetActor = actor;
        target->flags = flags | flag;
        Field_PlayEncounterEffect(actor, target);
        return 1;
    }
    return 0;
}
