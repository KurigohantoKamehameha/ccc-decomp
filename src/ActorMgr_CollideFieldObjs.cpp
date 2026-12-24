#include "game/actor.h"
#include "game/vec_copy.h"

extern "C" {
void Vfpu_Vec3Sub(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Add(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Scale(Pos3W *, const Pos3W *, float);
void Vfpu_Vec3Normalize(Pos3W *, const Pos3W *);
}
inline void Copy(Pos3W &o, const Pos3W &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Add(Pos3W &o, const Pos3W &a, const Pos3W &b) { Pos3W r; const Pos3W *q = &b; Vfpu_Vec3Add(&r, &a, q); Copy(o, r); }
inline Pos3W operator-(const Pos3W &a, const Pos3W &b) { Pos3W o; Pos3W r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline Pos3W operator+(const Pos3W &a, const Pos3W &b) { Pos3W o; Pos3W r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o; }
inline Pos3W operator*(const Pos3W &a, float k) { Pos3W o; Pos3W r; const Pos3W *q = &a; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); return o; }
inline void operator+=(Pos3W &a, const Pos3W &b) { Pos3W n; Pos3W *p = &n; Add(n, a, b); a = n; }
inline void Sub(Pos3W &o, const Pos3W &a, const Pos3W &b) { Pos3W r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Nrm(Pos3W &o, const Pos3W &a) { Pos3W r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }

struct Fobj { char p00[0xEC]; int flags; char pF0[0x80]; Pos3W pos; char p180[0x24]; float radius; };
struct Node { Actor *actor; Node *next; };
struct FNode { Fobj *obj; FNode *next; };
struct Group { char p[0x910]; Node head; char q[0x12F8]; };
struct FList { char p[0x230]; FNode head; };
struct FNode;
extern "C" {
extern Group g_ActorMgr[4];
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
                Node *head = &g_ActorMgr[j].head;
                for (Node *k = head->next; k != head; k = k->next) {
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
                        Nrm(n, dir);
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
