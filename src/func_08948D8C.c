#include "game/vec.h"

typedef struct E { char p[0xD4]; signed char flags; } E;
typedef struct D { unsigned char c[4]; } D;
typedef struct O { char p[0x30]; Vec3 pos; } O;
typedef struct A { char p[0x23E]; short id; } A;
D *func_0894D8E0(short);
Mat4 *func_089407B4(Mat4 *);
void func_08946EA0(Vec3 *, Vec3 *, Mat4 *);
void func_08941748(E *, float, unsigned char *);
Vec3 *func_08998788(Vec3 *, float, float, float);
int func_08948D8C(A *a, E *e, O *o, float *out)
{
    Mat4 m;
    if ((e->flags & 0x40) || (e->flags & 0x80)) {
        D *d = func_0894D8E0(a->id);
        Vec3 v;
        v.x = o->pos.x;
        v.y = o->pos.y;
        v.z = o->pos.z;
        func_08946EA0(&v, &v, func_089407B4(&m));
        func_08941748(e, v.z, &d->c[3]);
        if (!d->c[3]) return 0;
        if (out) *out = v.z;
    } else if (out) {
        Vec3 t;
        float x = o->pos.x, y = o->pos.y, z = o->pos.z;
        func_08998788(&t, x, y, z);
        func_08946EA0(&t, &t, func_089407B4(&m));
        *out = t.z;
    }
    return 1;
}
