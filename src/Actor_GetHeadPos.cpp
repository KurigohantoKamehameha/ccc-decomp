#include "game/vec.h"

struct __attribute__((aligned(16))) M { int m[12]; Vec3A pos; };
struct Actor;
extern "C" { Vec3A *Actor_BackupPos(Actor *); M Actor_GetHeadMatrix(Actor *); }
extern "C" void Actor_GetHeadPos(Actor *actor, Vec3A *out)
{
    Vec3A *p = Actor_BackupPos(actor);
    if (p) {
        *out = *p;
    }
    Vec3A v;
    M t;
    t = Actor_GetHeadMatrix(actor);
    Vec3A *pv = &v;
    float x = t.pos.x, y = t.pos.y, z = t.pos.z;
    v.x = x;
    v.y = y;
    v.z = z;
    *out = v;
}
