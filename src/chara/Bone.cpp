#include "game/ref.h"
#include "game/addr.h"
#include "game/bone_funcs.h"
#include "game/bone_ref_funcs.h"
#include "game/model_funcs.h"
#include "game/vfpu_funcs.h"

float *Bone_GetRotation(REF(Model) * bone, float *out, int id)
{
    float m[16];
    Model_GetWorldMatrixById(*bone, id, m);
    sceVfpuMemcpy((unsigned int *)out, (const unsigned int *)m, 0x40);
    out[0] = 1.0f;
    out[5] = 1.0f;
    out[10] = 1.0f;
    return out;
}

Vec4 *Bone_GetPosition(REF(Model) * bone, Vec4 *out, int id, Addr unused)
{
    Vec4 matrix[4];

    Model_GetWorldMatrixById(*bone, id, matrix);
    sceVfpuMemcpy((unsigned int *)out, (unsigned int *)&matrix[3], 0xC);
    return out;
}

int Bone_LoadPosition(Vec4 *out, REF(Model) * bone, int id)
{
    Bone_GetPosition(bone, out, id, (Addr)out);
    return 1;
}

int Bone_LoadRotation(float *out, REF(Model) * bone, int id)
{
    Vfpu_Mat4Identity(out);
    Bone_GetRotation(bone, out, id);
    return 1;
}

unsigned int Bone_LoadPositionOrZero(Vec4 *out, REF(Model) * bone, int id)
{
    Vfpu_Vec3Set(out, 0.0f, 0.0f, 0.0f);
    Bone_LoadPosition(out, bone, id);
    return 1;
}

struct S1;

struct S1 {
    int model;
};

int BoneRef_IsValid(REF(Model) * bone)
{
    if (!bone)
        return 0;
    if (!*bone)
        return 0;
    return 1;
}
