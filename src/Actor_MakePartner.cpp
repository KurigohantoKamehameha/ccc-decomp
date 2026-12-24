#include "game/save.h"
#include "game/actor_funcs.h"
#include "game/d_list_funcs.h"
#include "game/mem_funcs.h"
#include "game/actor_flag_groups.h"

extern "C" {

void Actor_MakePartner(const char *name)
{
    Actor *player = Actor_FindByKind(0);
    Actor *actor = Actor_FindByName(name);
    if (player && actor) {
        Actor *previous;
        unsigned int f;
        if (player->partner)
            player->partner->leader = 0;
        ActorMgr_Remove(actor);
        DList_InsertBefore((DListNode *)&g_ActorMgr[0].node, (DListNode *)&actor->node);
        DList_InsertBefore((DListNode *)&g_ActorMgr[0].link, (DListNode *)&actor->link);
        actor->owner = g_ActorMgr;
        actor->flags &= ~ACTOR_UNLINKED;
        previous = player->partner;
        if (previous) {
            previous->kind = actor->kind;
            previous->leader = 0;
        }
        player->partner = actor;
        actor->leader = player;
        actor->kind = 1;
        f = actor->flags | (ACTOR_ALWAYS_ACTIVE | ACTOR_IS_PARTNER);
        actor->flags = f;
        if (f & 0x40000) {
            if (actor->data) {
                Mem_Free(actor->data);
                actor->data = 0;
            }
            actor->flags &= ~ACTOR_OWNS_DATA;
        }
        actor->data = (char *)&g_Save + 0xEB0;
    }
}
}
