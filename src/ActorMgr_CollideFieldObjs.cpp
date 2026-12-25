#include "game/actor_funcs.h"
#include "game/field_obj_list.h"
#include "game/vec_ops.h"
#include "game/field_funcs.h"
#include "game/field_obj_globals.h"
#include "game/actor_flag_groups.h"

using namespace vec_ops;

extern "C" {
int Sphere_GetOverlap(const Pos3W *, const Pos3W *, float, float, float *);

void ActorMgr_CollideFieldObjs(void)
{
    if (Field_HasFlag(0x10000000))
        return;
    for (int i = 0; i < 4; i++) {
        FieldObjNode *h = &g_FieldObjLists[i]->head;
        for (FieldObjNode *n = h->next; n != &g_FieldObjLists[i]->head; n = n->next) {
            FieldObj *o = n->obj;
            if (o->flags & 0x10000)
                continue;
            if (!(o->flags & 4))
                continue;
            for (int j = 0; j < 4; j++) {
                ActorLink *head = &g_ActorMgr[j].node;
                for (ActorLink *k = head->next; k != head; k = k->next) {
                    Actor *actor = k->actor;
                    if (actor->stateFlags & ACTOR_STATE_DISABLED)
                        continue;
                    if (!(actor->flags & ACTOR_ALWAYS_ACTIVE) && actor->fadeStep == 5)
                        continue;
                    if (actor->flags & ACTOR_IMMOVABLE)
                        continue;
                    Pos3W pos, q, dir;
                    float push;
                    Pos3W n;
                    Pos3W *pn = &n;
                    Actor_GetPos(actor, &pos);
                    q = *(Pos3W *)&o->position;
                    q.y = 0.0f;
                    pos.y = 0.0f;
                    if (Sphere_GetOverlap(&pos, &q, actor->settings->radius, o->radius, &push)) {
                        Sub(n, pos, q);
                        dir = n;
                        Normalize(n, dir);
                        dir = n;
                        pos += dir * push;
                        pos.y = actor->pos.y;
                        Actor_SetPosVec(actor, &pos);
                    }
                }
            }
        }
    }
}
}
