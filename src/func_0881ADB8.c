#include "game/actor_action.h"
#include "game/funcs.h"

extern void func_08809A38(ActionActor *, int);

int func_0881ADB8(ActionActor *actor)
{
    if (actor->status & 2) {
        actor->requested = actor->primary;
        actor->current = -1;
        actor->status &= ~0x202u;
        actor->pending |= 2;
        actor->pending &= ~1u;
    } else if (actor->status & 0x200) {
        actor->requested = actor->secondary;
        actor->current = -1;
        actor->status &= ~0x200u;
        actor->pending |= 2;
        actor->pending &= ~1u;
    }
    if (actor->requested != actor->current) {
        actor->fCC = 0x1000000;
        actor->fD0 = -1;
        actor->current = actor->requested;
        actor->f60 = 35.0f;
        if (!(actor->pending & 0x20000000)) actor->blend = 0.25f;
        actor->pending &= ~0x20021010u;
        actor->f48 = 0;
        *actor->modelFlags |= 4;
        Script_PrepareSub(actor->script, actor->entries[actor->requested]);
        func_08809A38(actor, 0x100);
        return 1;
    }
    return 0;
}
