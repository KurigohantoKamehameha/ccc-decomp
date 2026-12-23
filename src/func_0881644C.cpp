#include "game/vec.h"

struct __attribute__((aligned(16))) Mat { Vec3WA x, y, z, w; };
struct Shp { int f0; float f4; char p8[8]; float f10; };
struct Model { int f0; };
struct Actor { char p[0xC]; int kind; int f10, f14; char p18[4]; int f1C; char p20[0x20]; int f40, f44, f48; char p4C[0x18]; int f64, f68, f6C, f70; char p74[0x60]; int fD4; char pD8[0x138]; Vec3WA f210; char p220[0x1D0]; Model model; char p3F4[0x554]; Shp *f948; char p94C[0x1280]; int f1BCC; };
struct Node { Actor *a; Node *next; };
struct Group { char p[0x910]; Node head; char q[0x12F8]; };
struct State { int f0, f4; };
struct Scr { int f0, f4, f8; };
extern "C" {
extern Group g_ActorMgr[4]; extern State g_GameState;
int Field_HasFlag(int); int func_08805724(void); int func_088160FC(Actor *); void func_088FCF98(Model *, int, Mat *); void Actor_GetPos(Actor *, Vec3WA *);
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
            n->a->f40 &= ~0x1000000;
    }
    for (i = 0; i < 4; i++) {
        h = &g_ActorMgr[i].head;
        for (n = h->next; n != h; n = n->next) {
            Actor *a = n->a;
            if (!(a->f40 & 0x40000000) && !(a->f1C & 0x1000) && a->f70 == 5)
                continue;
            if (a->f48 & 4)
                continue;
            if (a->f40 & 0x14000)
                continue;
            if (a->f64)
                continue;
            if (a->f68)
                continue;
            for (int j = i; j < 4; j++) {
                Node *k = &g_ActorMgr[j].head;
                for (Node *m = k->next; m != k; m = m->next) {
                    Actor *b = m->a;
                    if (a == b)
                        continue;
                    if (b->f40 & 0x14000)
                        continue;
                    if (!(b->f40 & 0x40000000) && !(b->f1C & 0x1000) && b->f70 == 5)
                        continue;
                    if (b->f48 & 4)
                        continue;
                    if (b->f64)
                        continue;
                    if (b->f68)
                        continue;
                    Vec3WA pa, pb, dir;
                    Mat mt;
                    float pen;
                    bool done = false;
                    float ra, rb;
                    if (g_GameState.f4 & 0x40) {
                        func_088FCF98(&a->model, func_088160FC(a), &mt);
                        pa.x = mt.w.x;
                        pa.y = 0.0f;
                        pa.z = mt.w.z;
                        func_088FCF98(&b->model, func_088160FC(b), &mt);
                        pb.x = mt.w.x;
                        pb.y = 0.0f;
                        pb.z = mt.w.z;
                        ra = a->f948->f10;
                        rb = b->f948->f10;
                    } else {
                        Actor_GetPos(a, &pa);
                        Actor_GetPos(b, &pb);
                        ra = a->f948->f10;
                        rb = b->f948->f10;
                    }
                    if (!func_088F4128(&pa, &pb, ra, rb, &pen))
                        continue;
                    if (func_0882171C(a, 0) && func_0882171C(b, 0) && (g_GameState.f4 & 1) && !(g_GameState.f4 & 2) && i == 0 && a->kind == 0 && i != j) {
                        if (Field_HasFlag(0x8000000))
                            continue;
                        if (a->fD4)
                            continue;
                        if (b->fD4)
                            continue;
                        if (func_08821E64(b->f14)) {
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
                    float wa = a->f948->f4, wb = b->f948->f4;
                    if (!done) {
                        Vec3WA t;
                        Vec3WA *pt = &t;
                        Sub(t, pa, pb);
                        dir = t;
                        Nrm(t, dir);
                        dir = t;
                        if (b->f1C & 0x80000040) {
                            Actor_GetPos(a, &pa);
                            Vec3WA u;
                            Vec3WA *q = &u;
                            Mul(u, dir, pen);
                            pa += u;
                            pa.y = a->f210.y;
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
                            pa.y = a->f210.y;
                            Actor_SetPosVec(a, &pa);
                            pb.y = b->f210.y;
                            Actor_SetPosVec(b, &pb);
                        }
                        a->f40 |= 0x1000000;
                        b->f40 |= 0x1000000;
                    } else {
                        Vec3WA t;
                        Vec3WA *pt = &t;
                        Sub(t, pa, pb);
                        dir = t;
                        Nrm(t, dir);
                        dir = t;
                        Actor_GetPos(a, &pa);
                        pa.y = a->f210.y;
                        Actor_SetPosVec(a, &pa);
                    }
                }
            }
        }
    }
}
