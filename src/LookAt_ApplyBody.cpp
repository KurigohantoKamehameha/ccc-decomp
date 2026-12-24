#include "game/vec.h"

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
int LookAt_IsMotionAllowed(Bone *);
int LookAt_IsBodyAllowed(Bone *);
void *Model_FindBoneIndex(void *, int);
void Model_GetBoneWorldMatrix(void *, void *, Mat *);
IMat Actor_GetBodyMatrix(void *);
float LookAt_GetMatrixYawDeg(Bone *, Mat *);
double floor(double);
float Angle_Diff(float, float);
float Mat4_GetYaw(Mat *);
int LookTurn_IsInRange(float *);
void LookTurn_StepYaw(float *, int, int, int);
float Mat4_GetPitch(Mat *);
float Mat4_GetRoll(Mat *);
void Vfpu_Mat4Identity(Mat *);
void sceVfpuMatrix4RotX(Mat *, Mat *, float);
void sceVfpuMatrix4RotY(Mat *, Mat *, float);
void sceVfpuMatrix4RotZ(Mat *, Mat *, float);
void Vfpu_Mat4Scale(Mat *, Mat *, float);
void Model_SetBoneWorldMatrix(void *, void *, Mat *);
void Model_RebuildBonesPruned(void *, int, const void *, int);
extern const char D_089A8568[1], D_089A8580[1];
}

inline float Round(float v)
{
    return floor(v + 0.5f);
}

inline float Fabs(float v)
{
    return __builtin_allegrex_abs_s(v);
}

inline void Bone::Aim(float cur, float turn, int arg, int free)
{
    zOrigin = cur;
    zGoal = turn + cur;
    LookTurn_StepYaw(&zOrigin, arg, LookTurn_IsInRange(&yOrigin), free);
}

extern "C" void LookAt_ApplyBody(Bone *bone)
{
    if (!LookAt_IsMotionAllowed(bone))
        return;
    if (!LookAt_IsBodyAllowed(bone))
        return;
    int part = 2;
    Mat m, t;
    void *node = Model_FindBoneIndex(bone->model, part);
    if (0x40 & bone->flags)
        Model_GetBoneWorldMatrix(bone->model, node, &m);
    else if (bone->actor && !(bone->flags & 4)) {
        t.i = Actor_GetBodyMatrix(bone->actor);
        IMat *p = &t.i;
        m.i = *p;
    } else
        Model_GetBoneWorldMatrix(bone->model, node, &m);
    float cur = LookAt_GetMatrixYawDeg(bone, &m);
    float Aturn;
    bool free;
    if (Fabs(Angle_Diff(Round(bone->yOrigin + bone->yCurrent), Round(cur))) - 30.0f <= 0.0f) {
        Aturn = 0.0f;
        free = !(bone->flags & 4);
    } else {
        Mat w;
        Model_GetBoneWorldMatrix(bone->model, node, &w);
        float ang = 57.29578f * Mat4_GetYaw(&w);
        Aturn = Angle_Diff(Round(bone->yOrigin + bone->yCurrent), Round(ang));
        float ab = Fabs(Aturn), lim = 30.0f, top = 60.0f;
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
        float rx = Mat4_GetPitch(&m);
        float rz = Mat4_GetRoll(&m);
        Vfpu_Mat4Identity(&m);
        sceVfpuMatrix4RotZ(&m, &m, rz);
        sceVfpuMatrix4RotX(&m, &m, rx);
        sceVfpuMatrix4RotY(&m, &m, ry);
        Vfpu_Mat4Scale(&m, &m, 0.01f);
        m.r.w = pos;
        Model_SetBoneWorldMatrix(bone->model, node, &m);
        if (bone->charaId == 9)
            Model_RebuildBonesPruned(bone->model, part, D_089A8568, 6);
        else
            Model_RebuildBonesPruned(bone->model, part, D_089A8580, 1);
    }
}
