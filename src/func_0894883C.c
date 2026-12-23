#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

typedef struct P { char p0[0x10]; char d[0x80]; short flags; } P;
typedef struct O { char p0[0x9C]; Vec3 pos; char pA8[0x8C]; float rx, ry, rz; char p140[0x50]; char a[8]; char b[1]; } O;
int func_08944860(void *);
void func_08947140(Mat4 *, Mat4 *, float, float, float);
void func_08946F6C(Vec3 *, void *, Mat4 *);
P *func_08944184(void);
void func_08946EA0(Vec3 *, Vec3 *, void *);
void func_0894883C(O *o, Vec3 *out)
{
    int on = func_08944860(o->a);
    short f;
    if (on) {
        Mat4 m;
        func_08947140(&m, &m, o->rx, o->ry, o->rz);
        func_08946F6C(out, o->b, &m);
        Vfpu_Vec3Add(out, out, &o->pos);
    } else {
        *out = o->pos;
    }
    f = func_08944184()->flags;
    on = 0;
    if ((f & 1) || (f & 2) || (f & 4) || (f & 0x20)) on = 1;
    if (on) func_08946EA0(out, out, func_08944184()->d);
}
