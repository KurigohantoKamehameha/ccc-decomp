#include "game/actor_action.h"
#include "game/funcs.h"

extern int func_08826B4C(ActionActor *);
extern void func_0880A710(ActionActor *);

int func_0881A9B8(ActionActor *actor)
{
    int action;
    if (actor->pending & 0x20) {
        actor->pending &= ~0x20u;
    } else {
        return -1;
    }
    int hp;
    if (actor->status & 0x4000) {
        hp = actor->partner ? func_08826B4C(actor->partner) : 1;
    } else {
        hp = func_08826B4C(actor);
    }
    if (hp <= 0 || (actor->status & 0x80)) {
        if (actor->flags & 0x10) action = 14;
        else if (actor->flags & 0x20) action = 7;
        else action = 17;
    } else {
        if (actor->flags & 0x10) action = 14;
        else if (actor->flags & 0x20) action = 7;
        else if (actor->flags & 0x80) action = 20;
        else if (actor->flags & 0x100) action = 21;
        else if (actor->flags & 0x200) action = 22;
        else if (actor->flags & 0x400) action = 25;
        else action = 16;
    }
    if (action != -1) {
        actor->current = -1;
        func_0880A710(actor);
    }
    return action;
}
