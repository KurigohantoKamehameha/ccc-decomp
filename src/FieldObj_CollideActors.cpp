#include "game/field_obj_list.h"
#include "game/save.h"
#include "game/field_obj.h"
#include "game/actor.h"
#include "game/game_flags.h"
#include "game/event_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/field_obj_globals.h"

extern "C" {
struct ANode {
    struct Actor *a;
    struct ANode *next;
};

struct L {
    struct ANode head;
    char p[0x1C10 - 8];
};

struct M {
    char p[0x910];
    struct L l[4];
};

extern struct M g_ActorMgr;
int FieldObj_IsActorInside(FieldObj *, struct Actor *);

void FieldObj_CollideActors(void)
{
    int i, j;
    if (g_GameState.flags & GAME_BATTLE_PENDING)
        return;
    for (i = 0; i < 4; i++) {
        struct ANode *h = &g_ActorMgr.l[i].head;
        struct ANode *an;
        for (an = h->next; an != h; an = an->next) {
            struct Actor *a = an->a;
            if (a->stateFlags & 0x4000)
                continue;
            if (!(a->flags & 0x1000) && a->fadeStep == 5)
                continue;
            for (j = 0; j < 4; j++) {
                FieldObjNode *n;
                if (i == j)
                    continue;
                for (n = ((FieldObjNode *)(((char * *)g_FieldObjLists)[j] + 0x230))->next;
                    n != (FieldObjNode *)(((char * *)g_FieldObjLists)[j] + 0x230); n = n->next) {
                    FieldObj *o = n->obj;
                    if (o->flags & 0x10200)
                        continue;
                    if (o->flags & 0x80000000) {
                        if (a->kind)
                            continue;
                    } else if (Event_IsActive())
                        continue;
                    if ((o->flags & 0x400000) && !(a->flags & 0x4000))
                        continue;
                    if (!(o->flags & 0x140))
                        continue;
                    if (!FieldObj_IsActorInside(o, a))
                        continue;
                    if (!a->group)
                        o->flags |= 0x400;
                    else
                        o->flags |= 0x800;
                    if (o->flags & 0x40)
                        o->flags |= 0x80;
                    if (o->flags & 0x100)
                        FieldObj_HitActor(o, a);
                }
            }
        }
    }
}
}
