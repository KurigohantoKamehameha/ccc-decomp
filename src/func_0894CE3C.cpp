#include "game/vec.h"

struct D { char p[0x30]; Vec3 pos; int w; unsigned char c[4]; };
struct A { char p[256]; Vec3 size; char t[574 - 268]; short id; };
struct E { Vec3 *z() { return (Vec3 *)f0; } float *f0; char p[36]; int tex; char q[212 - 44]; signed char flags; };
extern "C" { D *func_0894D86C(short); void Vfpu_Mat4Identity(Mat4A *); Mat4A *func_089407B4(Mat4A *); Mat4A *func_08940710(Mat4A *); void Vfpu_Mat4Mul(Mat4A *, Mat4A *, Mat4A *); void func_08946EA0(Vec3 *, Vec3 *, Mat4A *); void Vfpu_Vec3Scale(Vec3 *, Vec3 *, float); int func_08956180(int); void sceGuBlendFunc(int, int, int, int, int); void func_0894E7FC(Vec3 *, Vec3 *, unsigned, int); }
extern "C" void func_0894CE3C(A *o, E *e)
{
    Vec3 size = o->size;
    Vec3 scr;
    if ((int)size.x == 0) return;
    D *d = func_0894D86C(o->id);
    if (!(e->flags & 0x10)) {
        Mat4A m3, m1, m2;
        Vec3 p;
        Vfpu_Mat4Identity(&m1);
        m1.m[12] = d->pos.x; m1.m[13] = d->pos.y; m1.m[14] = d->pos.z;
        Vfpu_Mat4Mul(&m1, func_089407B4(&m2), &m1);
        p.x = m1.m[12]; p.y = m1.m[13]; p.z = m1.m[14];
        if (!(p.z < 0.0f)) return;
        float k = 1.0f / -p.z;
        func_08946EA0(&p, &p, func_08940710(&m3));
        Vfpu_Vec3Scale(&p, &p, k);
        scr.x = (p.x * 0.5f + 0.5f) * 480.0f;
        scr.y = (p.y * -0.5f + 0.5f) * 272.0f;
        scr.z = (p.z + 1.0f) * 16777215.0f;
    } else {
        scr.x = d->pos.x; scr.y = d->pos.y; scr.z = d->pos.z;
    }
    if (e->z()) scr.z = -e->z()->x;
    if (scr.x < 0.0f) scr.x = 0.0f;
    else if (scr.x > 480.0f) scr.x = 480.0f;
    if (scr.y < 0.0f) scr.y = 0.0f;
    else if (scr.y > 272.0f) scr.y = 272.0f;
    int mode = func_08956180(e->tex);
    if (mode == 0) sceGuBlendFunc(0, 2, 3, 0, 0);
    else if (mode == 1) sceGuBlendFunc(0, 2, 10, 0, -1);
    else if (mode == 2) sceGuBlendFunc(2, 2, 10, 0, -1);
    else if (mode == 3) sceGuBlendFunc(0, 2, 1, 0, 0);
    unsigned cc = d->c[1] << 8 | d->c[0]; cc |= d->c[3] << 24; cc |= d->c[2] << 16;
    func_0894E7FC(&scr, &size, cc, 0);
}
