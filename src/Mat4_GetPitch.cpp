#include "game/funcs.h"
#include "game/protos.h"
struct IMat;

struct V4 {
    float v[4];

    const float &x() const { return v[0]; }

    const float &y() const { return v[1]; }

    const float &z() const { return v[2]; }
};

struct M {
    V4 r[4];

    const V4 &row(int i) const { return r[i]; }
};

extern "C" float sceVfpuScalarAtan2(float, float);

extern "C" float Mat4_GetPitch(IMat *iMat)
{
    M *m = (M *)iMat;
    float r;
    float v = m->row(1).z() * m->row(2).y();
    if (v != 1.0f && v != -1.0f)
        r = sceVfpuScalarAtan2(
            -m->row(2).y(), Vfpu_Sqrtf(m->row(2).x() * m->row(2).x() + m->row(2).z() * m->row(2).z()));
    else
        r = m->row(2).y() * -1.5707964f;
    return r;
}
