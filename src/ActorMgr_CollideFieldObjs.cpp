#include "game/actor.h"
#include "game/field_obj_list.h"
#include "game/vec_ops.h"

extern "C" {
extern Actor g_ActorMgr[4];
extern FieldObjList *g_FieldObjLists[4];
int Field_HasFlag(int);
void Actor_GetPos(Actor *, Pos3W *);
void Actor_SetPosVec(Actor *, const Pos3W *);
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
                    Actor *a = k->actor;
                    if (a->stateFlags & ACTOR_STATE_DISABLED)
                        continue;
                    if (!(a->flags & ACTOR_ALWAYS_ACTIVE) && a->fadeStep == 5)
                        continue;
                    if (a->flags & ACTOR_IMMOVABLE)
                        continue;
                    Pos3W pos, q, dir;
                    float push;
                    Pos3W n;
                    Pos3W *pn = &n;
                    Actor_GetPos(a, &pos);
                    q = *(Pos3W *)&o->position;
                    q.y = 0.0f;
                    pos.y = 0.0f;
                    if (Sphere_GetOverlap(&pos, &q, a->settings->radius, o->radius, &push)) {
                        Sub(n, pos, q);
                        dir = n;
                        Normalize(n, dir);
                        dir = n;
                        pos += dir * push;
                        pos.y = a->pos.y;
                        Actor_SetPosVec(a, &pos);
                    }
                }
            }
        }
    }
}
}
