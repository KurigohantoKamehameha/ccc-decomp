#include "game/actor_funcs.h"
#include "game/funcs.h"
#include "game/actor_actions.h"

extern "C" {
extern int Chara_GetHp(Actor *);

int Actor_GetReactionAction(Actor *actor)
{
    int action;
    if (actor->stateFlags & ACTOR_STATE_HAS_REACTION) {
        actor->stateFlags &= ~ACTOR_STATE_HAS_REACTION;
    } else {
        return -1;
    }
    int hp;
    if (actor->flags & ACTOR_IS_MASTER) {
        hp = actor->partner ? Chara_GetHp(actor->partner) : 1;
    } else {
        hp = Chara_GetHp(actor);
    }
    if (hp <= 0 || (actor->flags & ACTOR_DEFEATED)) {
        if (actor->reactions & 0x10)
            action = 14;
        else if (actor->reactions & 0x20)
            action = 7;
        else
            action = ACTION_DEFEATED;
    } else {
        if (actor->reactions & 0x10)
            action = 14;
        else if (actor->reactions & 0x20)
            action = 7;
        else if (actor->reactions & ACTOR_REACTION_POISONED)
            action = ACTION_POISONED;
        else if (actor->reactions & ACTOR_REACTION_STUNNED)
            action = ACTION_STUNNED;
        else if (actor->reactions & 0x200)
            action = 22;
        else if (actor->reactions & ACTOR_REACTION_STUN_TICK)
            action = ACTION_STUN_TICK;
        else
            action = ACTION_HIT;
    }
    if (action != ACTION_NONE) {
        actor->currentAction = ACTION_NONE;
        Actor_HaltMove(actor);
    }
    return action;
}
}
