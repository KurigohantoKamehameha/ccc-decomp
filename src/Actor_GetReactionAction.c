#include "game/actor.h"
#include "game/funcs.h"

extern int Chara_GetHp(Actor *);
extern void Actor_HaltMove(Actor *);

int Actor_GetReactionAction(Actor *actor)
{
    int action;
    if (actor->stateFlags & 0x20) {
        actor->stateFlags &= ~0x20u;
    } else {
        return -1;
    }
    int hp;
    if (actor->flags & 0x4000) {
        hp = actor->partner ? Chara_GetHp(actor->partner) : 1;
    } else {
        hp = Chara_GetHp(actor);
    }
    if (hp <= 0 || (actor->flags & 0x80)) {
        if (actor->reactions & 0x10) action = 14;
        else if (actor->reactions & 0x20) action = 7;
        else action = 17;
    } else {
        if (actor->reactions & 0x10) action = 14;
        else if (actor->reactions & 0x20) action = 7;
        else if (actor->reactions & 0x80) action = 20;
        else if (actor->reactions & 0x100) action = 21;
        else if (actor->reactions & 0x200) action = 22;
        else if (actor->reactions & 0x400) action = 25;
        else action = 16;
    }
    if (action != -1) {
        actor->currentAction = -1;
        Actor_HaltMove(actor);
    }
    return action;
}
