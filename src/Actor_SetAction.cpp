#include "game/actor.h"

extern "C" {
int Chara_GetMp(Actor *);
int Chara_SetMp(Actor *, int);

void Actor_SetAction(Actor *actor, int action, int spendMp)
{
    actor->primaryAction = action;
    actor->flags |= 2;
    actor->flags &= ~0x80008;
    *(int *)actor->motionSet &= ~1;
    if (spendMp && (actor->options & 0x480) && Chara_GetMp(actor) <= 0)
        Chara_SetMp(actor, 1);
}
}
