#include "game/actor_funcs.h"

extern "C" {
int Chara_GetMp(Actor *);
int Chara_SetMp(Actor *, int);

void Actor_SetAction(Actor *actor, int action, int spendMp)
{
    actor->primaryAction = action;
    actor->flags |= ACTOR_HAS_PRIMARY_ACTION;
    actor->flags &= ~0x80008;
    actor->motionSet->flags &= ~1;
    if (spendMp && (actor->options & 0x480) && Chara_GetMp(actor) <= 0)
        Chara_SetMp(actor, 1);
}
}
