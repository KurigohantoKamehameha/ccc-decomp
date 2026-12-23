#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

extern Mat4 D_08B6C790[4];
extern float func_089469F0(float);
extern void sceVfpuMatrix4RotX(Mat4 *, float, Mat4 *);
extern void sceVfpuMatrix4RotY(Mat4 *, float, Mat4 *);
void func_08943AEC(void)
{
    Mat4 *m = D_08B6C790;
    Mat4 *a, *b;
    Vfpu_Mat4Identity(&m[0]);
    Vfpu_Mat4Identity(&m[1]);
    a = &m[2];
    Vfpu_Mat4Identity(a);
    b = &m[3];
    Vfpu_Mat4Identity(b);
    sceVfpuMatrix4RotX(a, func_089469F0(-90.0f), a);
    sceVfpuMatrix4RotY(b, func_089469F0(90.0f), b);
}
