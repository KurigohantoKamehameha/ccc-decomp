#include "game/vec.h"

struct __attribute__((aligned(16))) M { int m[12]; Vec3A pos; };
struct Actor;
extern "C" { Vec3A *Actor_BackupPos(Actor *); M func_08820388(Actor *); }
extern "C" void func_0882025C(Actor *a, Vec3A *out)
{
    Vec3A *p = Actor_BackupPos(a);
    if (p) {
        *out = *p;
    }
    Vec3A v;
    M t;
    t = func_08820388(a);
    Vec3A *pv = &v;
    float x = t.pos.x, y = t.pos.y, z = t.pos.z;
    v.x = x;
    v.y = y;
    v.z = z;
    *out = v;
}
