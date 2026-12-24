#include "game/vec.h"

extern "C" {
extern Mat4 g_IdentityMatrix;
extern float Mat4_Determinant(Mat4 *);
extern void sceVfpuMatrix4Inverse2(Mat4 *, float *, Mat4 *);

Mat4 Mat4_Inverse(Mat4 *m)
{
    Vec4 det;
    Mat4 r;
    det.x = Mat4_Determinant(m);
    if (det.x == 0.0f)
        return g_IdentityMatrix;
    sceVfpuMatrix4Inverse2(&r, &det.x, m);
    return r;
}
}
