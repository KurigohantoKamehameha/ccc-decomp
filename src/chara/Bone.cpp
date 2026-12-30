#include "game/bone_funcs.h"
#include "game/bone_ref_funcs.h"
#include "game/model_funcs.h"
#include "game/vfpu_funcs.h"

float *Bone_GetRotation(int *p, float *out, int a)
{
    float m[16];
    Model_GetWorldMatrixById((Model *)*p, a, m);
    sceVfpuMemcpy((unsigned int *)out, (const unsigned int *)m, 0x40);
    out[0] = 1.0f;
    out[5] = 1.0f;
    out[10] = 1.0f;
    return out;
}

unsigned int Bone_GetPosition(unsigned int *param_1, unsigned int param_2, unsigned int param_3, int arg3)
{
    unsigned char auStack_50[48];
    unsigned char auStack_20[16];

    Model_GetWorldMatrixById((Model *)*param_1, param_3, auStack_50);
    sceVfpuMemcpy((unsigned int *)param_2, (unsigned int *)auStack_20, 0xc);
    return param_2;
}

int Bone_LoadPosition(int p0, int p1, int p2)
{
    Bone_GetPosition((unsigned int *)p1, p0, p2, p0);
    return 0x1;
}

int Bone_LoadRotation(void *p0, int p1, int p2)
{
    Vfpu_Mat4Identity(p0);
    Bone_GetRotation((int *)p1, (float *)p0, p2);
    return 0x1;
}

unsigned int Bone_LoadPositionOrZero(void *param_1, int param_2, int param_3)
{
    Vfpu_Vec3Set(param_1, 0.0, 0.0, 0.0);
    Bone_LoadPosition((int)param_1, param_2, param_3);
    return 1;
}

struct S1;

struct S1 {
    int model;
};

int BoneRef_IsValid(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    if (p0 == 0) {
        return 0;
    }
    if (p0->model == 0) {
        return 0;
    }
    return 0x1;
}
