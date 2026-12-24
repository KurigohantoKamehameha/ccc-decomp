#include "game/save.h"
#include "game/actor.h"

extern Actor g_ActorMgr[4];
Actor *Actor_FindByKind(int); Actor *Actor_FindByName(int); void ActorMgr_Remove(Actor *); void DList_InsertBefore(ActorLink *, ActorLink *); void Mem_Free(void *);
void Actor_MakePartner(int name)
{
    Actor *p = Actor_FindByKind(0);
    Actor *a = Actor_FindByName(name);
    if (p && a) {
        Actor *q;
        unsigned int f;
        if (p->partner) p->partner->leader = 0;
        ActorMgr_Remove(a);
        DList_InsertBefore(&g_ActorMgr[0].node, &a->node);
        DList_InsertBefore(&g_ActorMgr[0].link, &a->link);
        a->owner = g_ActorMgr;
        a->flags &= ~ACTOR_UNLINKED;
        q = p->partner;
        if (q) {
            q->kind = a->kind;
            q->leader = 0;
        }
        p->partner = a;
        a->leader = p;
        a->kind = 1;
        f = a->flags | (ACTOR_ALWAYS_ACTIVE | ACTOR_IS_PARTNER);
        a->flags = f;
        if (f & 0x40000) {
            if (a->data) {
                Mem_Free(a->data);
                a->data = 0;
            }
            a->flags &= ~ACTOR_OWNS_DATA;
        }
        a->data = (char *)&g_Save + 0xEB0;
    }
}
