#include "game/actor.h"

extern Actor *func_08829A90(Actor *, void *, int, void *);
extern int func_08805944(void);
extern void Field_PlayEncounterEffect(Actor *, Actor *);
int func_08829CB8(Actor *s)
{
    Actor *target = func_08829A90(s, 0, -1, 0);
    if (target) {
        unsigned int flag = 0x80000000u;
        int duration;
        s->flags |= flag;
        if (s->partner) {
            s->partner->flags |= flag;
            s->partner->targetActor = target;
        }
        duration = 30;
        if (func_08805944() == 4)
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
