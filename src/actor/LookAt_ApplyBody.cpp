#include "game/vec.h"
#include "game/model_funcs.h"
#include "game/libc_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/look_at_funcs.h"
#include "game/angle_funcs.h"
#include "game/mat4_funcs.h"

struct IMat {
    int m[16];
} __attribute__((aligned(16)));

struct Rows {
    Vec4A x, y, z, w;
};

union Mat {
    IMat i;
    Rows r;
};

struct Bone {
    char p00[4];
    void *model, *actor;
    char pC[0x30];
    float yOrigin, yCurrent;
    char p44[0x20];
    int yYawDir;
    char p68[4];
    float zOrigin, zCurrent;
    char p74[4];
    float zGoal;
    char p7C[0x1B0];
    int bodyTurned;
    char p230[8];
    int flags;
    char p23C[0x3C];
    int charaId;
    inline void Aim(float cur, float turn, int arg, int free);
};

extern "C" {
int LookTurn_IsInRange(float *);
void LookTurn_StepYaw(float *, int, int, int);
IMat Actor_GetBodyMatrix(void *);
int LookTurn_IsInRange(float *);
void LookTurn_StepYaw(float *, int, int, int);
extern const char D_089A8568[1], D_089A8580[1];
}

inline float Round(float v)
{
    return floor(v + 0.5f);
}

inline float Abs(float v)
{
    return __builtin_allegrex_abs_s(v);
}

inline void Bone::Aim(float cur, float turn, int arg, int free)
{
    zOrigin = cur;
    zGoal = turn + cur;
    LookTurn_StepYaw(&zOrigin, arg, LookTurn_IsInRange(&yOrigin), free);
}

void LookAt_ApplyBody(Bone *bone)
{
    if (!LookAt_IsMotionAllowed((ActorMotion *)bone))
        return;
    if (!LookAt_IsBodyAllowed((ActorMotion *)bone))
        return;
    int part = 2;
    Mat m, t;
    void *node = (void *)Model_FindBoneIndex((Model *)bone->model, part);
    if (0x40 & bone->flags)
        Model_GetBoneWorldMatrix((Model *)bone->model, node, &m);
    else if (bone->actor && !(bone->flags & 4)) {
        t.i = Actor_GetBodyMatrix(bone->actor);
        IMat *iMat = &t.i;
        m.i = *iMat;
    } else
        Model_GetBoneWorldMatrix((Model *)bone->model, node, &m);
    float cur = LookAt_GetMatrixYawDeg(bone, (int)&m);
    float Aturn;
    bool free;
    if (Abs(Angle_Diff(Round(bone->yOrigin + bone->yCurrent), Round(cur))) - 30.0f <= 0.0f) {
        Aturn = 0.0f;
        free = !(bone->flags & 4);
    } else {
        Mat w;
        Model_GetBoneWorldMatrix((Model *)bone->model, node, &w);
        float ang = 57.29578f * Mat4_GetYaw(&w);
        Aturn = Angle_Diff(Round(bone->yOrigin + bone->yCurrent), Round(ang));
        float ab = Abs(Aturn), lim = 30.0f, top = 60.0f;
        free = !(bone->flags & 4);
        if (ab - lim <= 0.0f)
            Aturn = 0.0f;
        else {
            if (top < ab)
                lim += (ab - top);
            if (Aturn > 0.0f)
                Aturn -= lim;
            else
                Aturn += lim;
        }
    }
    bone->zOrigin = cur;
    int fr = free;
    bone->zGoal = Aturn + cur;
    LookTurn_StepYaw(&bone->zOrigin, bone->yYawDir, LookTurn_IsInRange(&bone->yOrigin), fr);
    if (Aturn != 0.0f) {
        if (++bone->bodyTurned > 0)
            bone->bodyTurned = 1;
    } else
        bone->bodyTurned = 0;
    if (bone->bodyTurned > 0) {
        float ry = (bone->zOrigin + bone->zCurrent) * 0.017453292f;
        Vec4A pos = m.r.w;
        float rx = Mat4_GetPitch((const Mat4 *)&m);
        float rz = Mat4_GetRoll(&m);
        Vfpu_Mat4Identity(&m);
        sceVfpuMatrix4RotZ(&m, &m, rz);
        sceVfpuMatrix4RotX(&m, &m, rx);
        sceVfpuMatrix4RotY(&m, &m, ry);
        Vfpu_Mat4Scale(&m, &m, 0.01f);
        m.r.w = pos;
        Model_SetBoneWorldMatrix(bone->model, node, &m);
        if (bone->charaId == 9)
            Model_RebuildBonesPruned(bone->model, part, (int)D_089A8568, 6);
        else
            Model_RebuildBonesPruned(bone->model, part, (int)D_089A8580, 1);
    }
}
