#include "game/vec.h"
#include "game/actor.h"
struct __attribute__((aligned(16))) Mat { Vec3WA x, y, z, w; };

struct Node { Actor *a; Node *next; };
struct Group { char p[0x910]; Node head; char q[0x12F8]; };
struct State { int f0, f4; };
struct Scr { int f0, f4, f8; };
extern "C" {
extern Group g_ActorMgr[4]; extern State g_GameState;
int Field_HasFlag(int); int func_08805724(void); int func_088160FC(Actor *); void func_088FCF98(ActorModel *, int, Mat *); void Actor_GetPos(Actor *, Vec3WA *);
int func_088F4128(Vec3WA *, Vec3WA *, float, float, float *); int func_0882171C(Actor *, int); int func_08821E64(int); void func_08968714(Actor *, Actor *, int, int, float);
Scr *func_0896852C(void); void Script_PrepareSub(Scr *, int); void Script_RunAt(Scr *, int); void Actor_SetPosVec(Actor *, Vec3WA *);
void Vfpu_Vec3Sub(Vec3WA *, const Vec3WA *, const Vec3WA *); void Vfpu_Vec3Add(Vec3WA *, const Vec3WA *, const Vec3WA *); void Vfpu_Vec3Scale(Vec3WA *, const Vec3WA *, float); void Vfpu_Vec3Normalize(Vec3WA *, const Vec3WA *);
}
inline void Copy(Vec3WA &o, const Vec3WA &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec3WA r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Add(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec3WA r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
inline void Mul(Vec3WA &o, const Vec3WA &a, float k) { Vec3WA r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); }
inline void Nrm(Vec3WA &o, const Vec3WA &a) { Vec3WA r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
inline void operator+=(Vec3WA &a, const Vec3WA &b) { Vec3WA n; Vec3WA *p = &n; Add(n, a, b); a = n; }
extern "C" void func_0881644C(void)
{
    if (Field_HasFlag(0x10000000))
        return;
    if (func_08805724())
        return;
    Node *n;
    Node *h;
    int i;
    for (i = 0; i < 4; i++) {
        h = &g_ActorMgr[i].head;
        for (n = h->next; n != h; n = n->next)
            n->a->stateFlags &= ~0x1000000;
    }
    for (i = 0; i < 4; i++) {
        h = &g_ActorMgr[i].head;
        for (n = h->next; n != h; n = n->next) {
            Actor *a = n->a;
            if (!(a->stateFlags & 0x40000000) && !(a->flags & 0x1000) && a->f70 == 5)
                continue;
            if (a->f48 & 4)
                continue;
            if (a->stateFlags & 0x14000)
                continue;
            if (a->hidden)
                continue;
            if (a->nextHidden)
                continue;
            for (int j = i; j < 4; j++) {
                Node *k = &g_ActorMgr[j].head;
                for (Node *m = k->next; m != k; m = m->next) {
                    Actor *b = m->a;
                    if (a == b)
                        continue;
                    if (b->stateFlags & 0x14000)
                        continue;
                    if (!(b->stateFlags & 0x40000000) && !(b->flags & 0x1000) && b->f70 == 5)
                        continue;
                    if (b->f48 & 4)
                        continue;
                    if (b->hidden)
                        continue;
                    if (b->nextHidden)
                        continue;
                    Vec3WA pa, pb, dir;
                    Mat mt;
                    float pen;
                    bool done = false;
                    float ra, rb;
                    if (g_GameState.f4 & 0x40) {
                        func_088FCF98(&a->resource, func_088160FC(a), &mt);
                        pa.x = mt.w.x;
                        pa.y = 0.0f;
                        pa.z = mt.w.z;
                        func_088FCF98(&b->resource, func_088160FC(b), &mt);
                        pb.x = mt.w.x;
                        pb.y = 0.0f;
                        pb.z = mt.w.z;
                        ra = a->settings->radius;
                        rb = b->settings->radius;
                    } else {
                        Actor_GetPos(a, &pa);
                        Actor_GetPos(b, &pb);
                        ra = a->settings->radius;
                        rb = b->settings->radius;
                    }
                    if (!func_088F4128(&pa, &pb, ra, rb, &pen))
                        continue;
                    if (func_0882171C(a, 0) && func_0882171C(b, 0) && (g_GameState.f4 & 1) && !(g_GameState.f4 & 2) && i == 0 && a->kind == 0 && i != j) {
                        if (Field_HasFlag(0x8000000))
                            continue;
                        if (a->blinkTime)
                            continue;
                        if (b->blinkTime)
                            continue;
                        if (func_08821E64(b->id)) {
                            func_08968714(a, b, 0, 0, 0.0f);
                            done = true;
                        }
                    }
                    if (a->f48 & 8)
                        continue;
                    if (b->f48 & 8)
                        continue;
                    if (b->f1BCC != -1 && a->kind == 0) {
                        Scr *s = func_0896852C();
                        if (s) {
                            Script_PrepareSub(s, b->f1BCC);
                            Script_RunAt(s, s->f8);
                        }
                    }
                    float wa = a->settings->f4, wb = b->settings->f4;
                    if (!done) {
                        Vec3WA t;
                        Vec3WA *pt = &t;
                        Sub(t, pa, pb);
                        dir = t;
                        Nrm(t, dir);
                        dir = t;
                        if (b->flags & 0x80000040) {
                            Actor_GetPos(a, &pa);
                            Vec3WA u;
                            Vec3WA *q = &u;
                            Mul(u, dir, pen);
                            pa += u;
                            pa.y = a->pos.y;
                            Actor_SetPosVec(a, &pa);
                        } else {
                            float sum = wa + wb;
                            Actor_GetPos(a, &pa);
                            Actor_GetPos(b, &pb);
                            Vec3WA u;
                            Mul(u, dir, pen * wb / sum);
                            pa += u;
                            Vec3WA q;
                            Mul(q, dir, pen * wa / sum);
                            Mul(u, q, -1.0f);
                            pb += u;
                            pa.y = a->pos.y;
                            Actor_SetPosVec(a, &pa);
                            pb.y = b->pos.y;
                            Actor_SetPosVec(b, &pb);
                        }
                        a->stateFlags |= 0x1000000;
                        b->stateFlags |= 0x1000000;
                    } else {
                        Vec3WA t;
                        Vec3WA *pt = &t;
                        Sub(t, pa, pb);
                        dir = t;
                        Nrm(t, dir);
                        dir = t;
                        Actor_GetPos(a, &pa);
                        pa.y = a->pos.y;
                        Actor_SetPosVec(a, &pa);
                    }
                }
            }
        }
    }
}
