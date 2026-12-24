#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

extern "C" {
Vec3W *Vec3_AddTo(Vec3W *a, Vec3W *b)
{
    struct Vec3W r, t;
    Vfpu_Vec3Add(&t, a, b);
    r.x = t.x;
    r.y = t.y;
    r.z = t.z;
    *a = r;
    return a;
}
}
