#include "game/vec.h"
#include "game/actor_funcs.h"

struct __attribute__((aligned(16))) M {
    int m[12];
    Vec3A pos;
};

extern "C" {
M Actor_GetHeadMatrix(Actor *);
}

void Actor_GetHeadPos(Actor *actor, AnyVec3 *out)
{
    Vec3A *p = (Vec3A *)Actor_BackupPos(actor);
    if (p) {
        *(Vec3A *)out = *p;
    }
    Vec3A v;
    M t;
    t = Actor_GetHeadMatrix(actor);
    Vec3A *pv = &v;
    float x = t.pos.x, y = t.pos.y, z = t.pos.z;
    v.x = x;
    v.y = y;
    v.z = z;
    *(Vec3A *)out = v;
}
