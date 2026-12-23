#include "game/actor.h"

extern Actor *Actor_FindNearestByLevel(Actor *, void *, int, void *);
extern int Day_GetRound(void);
extern void Field_PlayEncounterEffect(Actor *, Actor *);
int Actor_StartAutoBattle(Actor *s)
{
    Actor *target = Actor_FindNearestByLevel(s, 0, -1, 0);
    if (target) {
        unsigned int flag = 0x80000000u;
        int duration;
        s->flags |= flag;
        if (s->partner) {
            s->partner->flags |= flag;
            s->partner->targetActor = target;
        }
        duration = 30;
        if (Day_GetRound() == 4)
            duration = 90;
        s->timer = duration;
        s->targetActor = target;
        unsigned int flags = target->flags;
        target->targetActor = s;
        target->flags = flags | flag;
        Field_PlayEncounterEffect(s, target);
        return 1;
    }
    return 0;
}
