#include "game/funcs.h"
#include "game/protos.h"
typedef struct M4 { float m[16]; } M4;
extern M4 D_08B6C790[4];
extern float func_089469F0(float);
extern void sceVfpuMatrix4RotX(M4 *, float, M4 *);
extern void sceVfpuMatrix4RotY(M4 *, float, M4 *);
void func_08943AEC(void)
{
    M4 *m = D_08B6C790;
    M4 *a, *b;
    Vfpu_Mat4Identity(&m[0]);
    Vfpu_Mat4Identity(&m[1]);
    a = &m[2];
    Vfpu_Mat4Identity(a);
    b = &m[3];
    Vfpu_Mat4Identity(b);
    sceVfpuMatrix4RotX(a, func_089469F0(-90.0f), a);
    sceVfpuMatrix4RotY(b, func_089469F0(90.0f), b);
}
