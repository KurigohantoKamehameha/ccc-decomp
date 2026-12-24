#include "game/actor.h"
#include "game/vec_ops.h"

struct Fobj { char p00[0xEC]; int flags; char pF0[0x80]; Pos3W pos; char p180[0x24]; float radius; };
struct FNode { Fobj *obj; FNode *next; };
struct FList { char p[0x230]; FNode head; };
extern "C" {
extern Actor g_ActorMgr[4];
extern FList *g_FieldObjLists[4];
int Field_HasFlag(int);
void Actor_GetPos(Actor *, Pos3W *);
void Actor_SetPosVec(Actor *, const Pos3W *);
int Sphere_GetOverlap(const Pos3W *, const Pos3W *, float, float, float *);
void ActorMgr_CollideFieldObjs(void)
{
    if (Field_HasFlag(0x10000000))
        return;
    for (int i = 0; i < 4; i++) {
        FNode *h = &g_FieldObjLists[i]->head;
        for (FNode *n = h->next; n != &g_FieldObjLists[i]->head; n = n->next) {
            Fobj *o = n->obj;
            if (o->flags & 0x10000)
                continue;
            if (!(o->flags & 4))
                continue;
            for (int j = 0; j < 4; j++) {
                ActorLink *head = &g_ActorMgr[j].node;
                for (ActorLink *k = head->next; k != head; k = k->next) {
                    Actor *a = k->actor;
                    if (a->stateFlags & 0x4000)
                        continue;
                    if (!(a->flags & 0x1000) && a->fadeStep == 5)
                        continue;
                    if (a->flags & 0x40)
                        continue;
                    Pos3W pos, q, dir;
                    float push;
                    Pos3W n;
                    Pos3W *pn = &n;
                    Actor_GetPos(a, &pos);
                    q = o->pos;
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
