#include "game/vec.h"
#include "game/actor_funcs.h"

struct FMat {
    Vec4 x, y, z, w;

    FMat() {}

    FMat(const Vec4 &a, const Vec4 &b, const Vec4 &c, const Vec4 &d) : x(a), y(b), z(c), w(d) {}
};

extern "C" Mat4 Actor_GetWorldMatrix(Actor *);

void Actor_UpdateWorldMatrix(Actor *actor)
{
    FMat a;
    *(Mat4 *)&a = Actor_GetWorldMatrix(actor);
    FMat b(a.x, a.y, a.z, a.w);
    actor->model.matrix = *(Mat4 *)&b;
}
