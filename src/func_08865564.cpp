#include "game/stl.h"
struct Unit;
struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) { x = o.x; y = o.y; z = o.z; } };
struct Msg { int f0, f4, f8, fC, f10, f14, f18; V pos; unsigned char f30, f31; Msg() {}  };
struct Side { char p[0x14]; int f14; };
struct Unit { char p[4]; Side *f4; char q[0xC]; int f14; char r[0x123C]; int f1254, f1258; List<Msg> f125C; Msg f1260; };
struct Battle { char p[0x324]; int f324; char q[0x10]; int f338[2]; char r[0xC8]; int f408[2]; int *Lim() { return f338; } };
extern "C" {
Battle *Battle_Get(void);
void func_0883F5A0(Battle *, Unit *);
int func_0884BE5C(int, int);
}
inline LIterBase Insert(const LIterBase &pos, const Msg &x)
{
    TNode<Msg> *n = (TNode<Msg> *)Mem_New(sizeof(TNode<Msg>));
    new (&n->data) Msg(x);
    n->next = pos.node;
    n->prev = pos.node->prev;
    pos.node->prev->next = n;
    pos.node->prev = n;
    return LIterBase(n);
}
inline LIterBase Insert2(const LIterBase &pos, const Msg &x)
{
    const LIterBase *pp = &pos;
    const Msg *px = &x;
    TNode<Msg> *n = (TNode<Msg> *)Mem_New(sizeof(TNode<Msg>));
    new (&n->data) Msg(*px);
    n->next = pp->node;
    n->prev = pp->node->prev;
    pp->node->prev->next = n;
    pp->node->prev = n;
    return LIterBase(n);
}
inline LIterBase Insert3(LIterBase pos, const Msg &x)
{
    LIterBase *pp = &pos;
    TNode<Msg> *n = (TNode<Msg> *)Mem_New(sizeof(TNode<Msg>));
    new (&n->data) Msg(x);
    LNode *p = pp->node, *q = p->prev;
    n->next = p;
    n->prev = q;
    q->next = n;
    p->prev = n;
    return LIterBase(n);
}
extern "C" void func_08865564(Unit *u, int kind, int a, int b, int c, int d, int e, unsigned char f)
{
    Msg m;
    V z;
    z.x = 0;
    z.y = 0;
    z.z = 0;
    m.pos = z;
    m.f31 = 0;
    m.f0 = kind;
    m.f4 = (int)u;
    m.f8 = a;
    m.fC = b;
    m.f10 = c;
    m.f14 = e;
    m.f18 = d;
    m.f30 = f;
    if (kind <= 0) {
        u->f1260 = m;
        Battle *bt = Battle_Get();
        if (bt)
            func_0883F5A0(bt, u);
    } else
        u->f125C.push_back(m);
    Battle *bt = Battle_Get();
    if (bt) {
        int i;
        int *cmds = bt->f408;
        int c = bt->f324[cmds];
        if (c == 9 || c == 10) {
            if (!func_0884BE5C(u->f14, 0)) {
                i = u->f4->f14;
                int *v = bt->f338;
                if (kind < v[i])
                    bt->f338[i] = kind;
            }
        } else if (c == 11 || c == 12) {
            if (!func_0884BE5C(u->f14, 1)) {
                i = u->f4->f14;
                int *v = bt->f338;
                if (kind - 0x89 < v[i])
                    bt->f338[i] = kind - 0x89;
            }
        }
    }
}
