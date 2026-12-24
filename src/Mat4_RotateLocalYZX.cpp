#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

extern "C" {
void sceVfpuMatrix4RotX(Mat4 *, float, Mat4 *);
void sceVfpuMatrix4RotY(Mat4 *, float, Mat4 *);
void sceVfpuMatrix4RotZ(Mat4 *, float, Mat4 *);

void Mat4_RotateLocalYZX(Mat4 *out, Mat4 *b, float x, float y, float z)
{
    Mat4 r;
    Vfpu_Mat4Identity(&r);
    sceVfpuMatrix4RotY(&r, y, &r);
    sceVfpuMatrix4RotZ(&r, z, &r);
    sceVfpuMatrix4RotX(&r, x, &r);
    Vfpu_Mat4Mul(b, b, &r);
    *out = *b;
}
}
