#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

extern "C" {
extern Mat4 g_EffectContext[4];
extern float Math_DegToRad(float);
extern void sceVfpuMatrix4RotX(Mat4 *, float, Mat4 *);
extern void sceVfpuMatrix4RotY(Mat4 *, float, Mat4 *);

void EffectContext_Init(void)
{
    Mat4 *m = g_EffectContext;
    Mat4 *a, *b;
    Vfpu_Mat4Identity(&m[0]);
    Vfpu_Mat4Identity(&m[1]);
    a = &m[2];
    Vfpu_Mat4Identity(a);
    b = &m[3];
    Vfpu_Mat4Identity(b);
    sceVfpuMatrix4RotX(a, Math_DegToRad(-90.0f), a);
    sceVfpuMatrix4RotY(b, Math_DegToRad(90.0f), b);
}
}
