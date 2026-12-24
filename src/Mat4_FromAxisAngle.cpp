#include "game/vec.h"
#include "game/mat4_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
Mat4 *Mat4_FromAxisAngle(Mat4 *out, const void *unused, Vec4 *q, float a)
{
    struct Vec4 t = *q;
    struct Vec4 u, w;
    struct Mat4 m;
    Vfpu_Vec4Normalize(&u, &t);
    Vfpu_QuatFromAxisAngle(&w, &u, a);
    Vfpu_QuatToMat4(&m, &w);
    *out = m;
    return out;
}
}
