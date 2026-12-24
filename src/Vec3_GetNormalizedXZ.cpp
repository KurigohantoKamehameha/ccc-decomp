#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
struct V {
    float x, y, z, w;

    V() {}

    V(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}

    V(const V &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

void Vec3_GetNormalizedXZ(void *outArg, const void *inArg)
{
    V *out = (V *)outArg;
    V *in = (V *)inArg;
    float s = Vfpu_Sqrtf(in->x * in->x + in->z * in->z);
    if (s != 0.0f)
        s = 1.0f / s;
    *out = V(in->x * s, 0.0f, in->z * s, 0.0f);
}
}
