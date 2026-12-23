#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

struct O { int a; signed char flags; char p5[3]; struct Vec3 f8; struct Vec3 f14; };
extern float D_08AEFED4;
void *func_08944534(struct O *, int, int, float); float func_08944270(struct O *, int, int);
void func_089453FC(struct O *, struct Vec3 *, int, int, void *, float);
void func_08998824(struct Vec3 *, struct Vec3 *, struct Vec3 *);
float func_08956110(int);
void func_089454B8(struct O *o, int k)
{
    void *e = func_08944534(o, k, 0x14, D_08AEFED4);
    float f;
    if (!e) return;
    f = func_08944270(o, k, 0x14);
    if (f == 0.0f) return;
    func_089453FC(o, &o->f14, k, 0x14, e, f);
    if (o->flags & 8) func_08998824(&o->f14, &o->f14, &o->f8);
    if (o->flags & 4) Vfpu_Vec3Scale(&o->f14, &o->f14, func_08956110(k));
}
