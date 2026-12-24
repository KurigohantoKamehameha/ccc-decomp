#include "game/vec.h"
#include "game/mat4_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
Mat4 *Mat4_RotateYXZ(Mat4 *out, Mat4 *in, float x, float y, float z)
{
    struct Mat4 mx, my, mz, t1, t2;
    sceVfpuMatrix4RotY(&my, 0, y);
    sceVfpuMatrix4RotX(&mx, 0, x);
    sceVfpuMatrix4RotZ(&mz, 0, z);
    Vfpu_Mat4Mul(&t1, &my, &mx);
    Vfpu_Mat4Mul(&t2, &t1, &mz);
    Vfpu_Mat4Mul(out, in, &t2);
    return out;
}
}
