#include "game/vec.h"
#include "game/mat4_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
void Mat4_RotateLocalZYX(Mat4 *out, Mat4 *b, float x, float y, float z)
{
    Mat4 r;
    Vfpu_Mat4Identity(&r);
    sceVfpuMatrix4RotZ(&r, &r, z);
    sceVfpuMatrix4RotY(&r, &r, y);
    sceVfpuMatrix4RotX(&r, &r, x);
    Vfpu_Mat4Mul(b, b, &r);
    *out = *b;
}
}
