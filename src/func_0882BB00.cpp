#include "game/vec.h"

struct Actor { char p[0xEC]; int fEC; char q[0x930]; Vec3A pos; };
struct Shape { char p[0x28]; int f28, f2C; short Id() const { return f28 & 0xFFFF; } };
struct Obj { int f0; Shape *shape; Actor *f8; Actor *fC; };
struct Node { Obj *obj; Node *next; };
struct Tab { char p[0x44]; int *f44; };
struct Tab2 { char p[0x1C0]; Tab t; };
struct Scr { char p[0x44]; int *f44; char q[0x34]; Tab2 *f7C; int Get(int i) { int r = (int)(f44 + i); return ((int *)r)[2]; } };
struct Me { char p[0x1C]; int f1C; char q[0x20]; int f40; char r[0x1CC]; Vec3A f210; };
extern "C" {
extern Node D_08B64DF8;
Scr *func_0896852C(void);
int func_08961778(void);
int func_089681BC(void);
void func_08807764(Me *);
int func_088F420C(const Vec3A *, const Vec3A *, float, float);
int Shape_ContainsPoint(const Vec3A *, Shape *, const Vec3A *);
Shape *func_0895BB60(void);
void func_0895BB44(Shape *);
void func_0893A8D4(Scr *, int, int);
void Script_UpdateSub(Scr *, int);
void func_0882BB00(Me *s)
{
    Scr *scr = func_0896852C();
    int ok = func_08961778();
    if (s->f40 & 2)
        return;
    if (!(s->f1C & 0x800000)) {
    } else if (!(s->f1C & 0x4000))
        return;
    if (!ok)
        return;
    if (!scr)
        return;
    if (!func_089681BC())
        return;
    func_08807764(s);
    Vec3A p;
    p.x = s->f210.x;
    p.y = s->f210.y;
    p.z = s->f210.z;
    for (Node *n = D_08B64DF8.next; n != &D_08B64DF8; n = n->next) {
        Obj *o = n->obj;
        if (o->f0 & 1)
            continue;
        if (!o->shape && !o->f8 && !o->fC)
            continue;
        Shape *sh = o->shape;
        Vec3A *pos = o->fC ? &o->fC->pos : (Vec3A *)sh;
        short id = sh->Id();
        if (id == -1)
            continue;
        if ((s->f1C & 0x800000) && !(sh->f2C & 0x8000))
            continue;
        if (!(s->f1C & 0x800000) && (sh->f2C & 0x8000))
            continue;
        if (o->f8 && (o->f8->fEC & 0x10000))
            continue;
        if (!(0x80 & sh->f2C)) {
            if (!func_088F420C(&p, pos, 0.0f, 15.0f))
                continue;
        }
        if (!Shape_ContainsPoint(pos, sh, &p))
            continue;
        if (sh->f2C & 0x80) {
            Shape *cur = func_0895BB60();
            if (sh == cur)
                continue;
            int *q = scr->f44 + id;
            if (cur) {
                Tab *t = &scr->f7C->t;
                if ((char *)t->f44 + q[2] == (char *)t->f44 + scr->f44[cur->Id() + 2]) {
                    func_0895BB44(sh);
                    continue;
                }
            }
            func_0893A8D4(scr, 2, q[2]);
            Script_UpdateSub(scr, 2);
            func_0895BB44(sh);
        }
        continue;
    }
}
}
