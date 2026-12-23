#include "game/vec.h"

struct V4 { float x, y, z, r; } __attribute__((aligned(16)));
struct Scale { char p0[8]; float f8; };
struct Actor; extern "C" Actor *func_088210D4(Actor *, float, int);
struct Actor { char p00[0xC]; int kind; char p10[8]; int f18; int flags; char p20[0x20]; int f40; char p44[8]; int f4C; char p50[0x14]; int f64, f68; char p6C[4]; int f70, f74, f78; char p7C[0x68]; int fE4; char pE8[0x25C]; int f344; char p348[0xA8]; int model; char p3F4[0x538]; Actor *f92C; char p930[0x18]; Scale *f948; char p94C[0xD4]; Vec3A pos; char pA30[0x10]; Vec3A old; };
struct Node { Actor *a; Node *next; };
struct Cam { char p0[0x50]; int view; char p54[0x2DC]; float x, y, z; char p33C[0x80]; int who; };
struct List { char p0[0x910]; Node head; char p918[4]; Node head2; char p924[0x12EC]; };
struct State { int f0, f4; };
extern "C" { extern List g_ActorMgr[4]; extern State g_GameState; extern Cam *D_08A27468; int CharaRes_AllReady(void); void func_08817E7C(void); void func_08829D94(Actor *); void func_08829E4C(Actor *); int func_08805724(void); void func_0880BBD8(Actor *); void func_08808DB8(Actor *); Actor *Actor_FindByKind(int); void Actor_GetPos(Actor *, Vec3A *); Actor *func_088210D4(Actor *, float, int); int func_089682E8(void); void Vfpu_Vec3Sub(Vec3A *, const Vec3A *, const Vec3A *); void func_088FC820(int *, V4 *, float *); int func_088F3584(int *, V4 *, float); void func_0882380C(Actor *); }
inline void Sub(Vec3A &o, const Vec3A &a, const Vec3A &b) { Vec3A r; Vfpu_Vec3Sub(&r, &a, &b); o.x = r.x; o.y = r.y; o.z = r.z; }
extern "C" void Proc_UpdateInput(void)
{
    Node*h;
    Node *n;
    int i;
    if (!CharaRes_AllReady())
        return;
    func_08817E7C();
    if (!g_GameState.f0)
    {
        for (i = 0; i <= 3; i++)
        {
            Node *h = &(g_ActorMgr + i)->head2;
            for (n = h->next; n != h; n = n->next)
            {
                Actor *a = n->a;
                if (!a->f68 && !a->f64)
                {
                    func_08829D94(a);
                    func_08829E4C(a);
                }
            }
        }
    }
    for (i = 0; i <= 3; i++)
    {
        Node *h = &g_ActorMgr[i].head;
        for (n = h->next; n != h;)
        {
            Actor *a = n->a;
            n = n->next;
            if (0x4000 & a->f40)
                continue;
            char go = 0;
            if ((a->flags & 0x200000) && (a->f74 == 60 || func_08805724()))
                go = 1;
            if (a->flags & 0x2000000)
                go = 1;
            if (go)
            {
                func_0880BBD8(a);
                a->f74 = a->f78;
                a->flags |= 0x40000000;
                a->flags = a->flags & (~0x2000000);
                func_08808DB8(a);
            }
        }
    }
    Vec3A eye;
    Actor *who = Actor_FindByKind(D_08A27468->who);
    if (who)
        Actor_GetPos(who, &eye);
    else
    {
        Vec3A t;
        Vec3A *pt = &t;
        t.x = D_08A27468->x;
        t.y = D_08A27468->y;
        t.z = D_08A27468->z;
        eye = t;
    }
    for (i = 0; i < 4; i++)
    {
        Node *h = &g_ActorMgr[i].head;
        for (n = h->next; n != h; n = n->next)
        {
            Actor *a = n->a;
            if (a->f40 & 0x4000)
                continue;
            if (!a->f18)
                a->f92C = func_088210D4(a, 8.1f, 0);
            else
                a->f92C = func_088210D4(a, 99999.9f, 0);
            int was = a->flags;
            a->flags &= ~4;
            if (!g_GameState.f0)
                a->flags &= ~0x400;
            if (a->f68)
            {
                a->f64 = a->f68;
                a->f68 = 0;
            }
            a->f40 &= ~8;
            if (!(a->flags & 0x80) && !a->fE4)
            {
                if (a->f70 == 5 && (!(0x800000 & func_089682E8()) || !func_08805724()))
                    a->flags |= 4;
                else
                    if (!(a->f40 & 0x8000000))
                    {
                        int *zview = &D_08A27468->view;
                        int vis = 1;
                        if (g_GameState.f4 & 0x40)
                        {
                            Vec3A d;
                            Sub(d, eye, a->pos);
                            if (d.x * d.x + d.y * d.y + d.z * d.z < 36.0f || (a->f344 & 1))
                                vis = 0;
                        }
                        if (vis)
                        {
                            V4 s;
                            func_088FC820(&a->model, &s, &s.r);
                            s.r *= a->f948->f8;
                            s.x *= a->f948->f8;
                            s.y *= a->f948->f8;
                            s.z *= a->f948->f8;
                            s.x += a->pos.x;
                            s.y += a->pos.y;
                            s.z += a->pos.z;
                            if (!func_088F3584(zview, &s, s.r))
                                a->flags |= 4;
                        }
                    }
            }
            if ((was & 4) && !(a->flags & 4))
                a->f40 |= 8;
            if (a->flags & 0x200000) { if ((a->flags & 4) || a->f70 == 5) a->f74++; else a->f74 = 0; }
            if (!g_GameState.f0)
                func_0882380C(a);
            a->old = a->pos;
        }
    }
    if (func_08805724() || g_GameState.f0)
        return;
    for (i = 0; i < 4; i++)
    {
        h = &g_ActorMgr[i].head;
        for (n = h->next; n != h; n = n->next)
        {
            if (n->a->kind == 0)
                n->a->f4C &= 0x40000;
            else
                n->a->f4C &= 0x40008;
        }
    }
}
