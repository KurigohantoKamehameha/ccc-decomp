#include "game/vec.h"

extern "C" {
void sceVfpuMatrix4RotY(struct Mat4 *, struct Mat4 *, float);
void sceVfpuMatrix4RotX(struct Mat4 *, struct Mat4 *, float);
void sceVfpuMatrix4RotZ(struct Mat4 *, struct Mat4 *, float);
void Vfpu_Mat4Mul(struct Mat4 *, struct Mat4 *, struct Mat4 *);

struct Mat4 *Mat4_RotateYXZ(struct Mat4 *out, struct Mat4 *in, float x, float y, float z)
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
