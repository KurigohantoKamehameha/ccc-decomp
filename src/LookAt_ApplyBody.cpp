#include "game/vec.h"

struct IMat { int m[16]; } __attribute__((aligned(16)));
struct Rows { Vec4A x, y, z, w; };
union Mat { IMat i; Rows r; };
struct Bone { char p00[4]; void *f4, *f8; char pC[0x30]; float f3C, f40; char p44[0x20]; int f64; char p68[4]; float f6C, f70; char p74[4]; float f78; char p7C[0x1B0]; int f22C; char p230[8]; int flags; char p23C[0x3C]; int f278; inline void Aim(float cur, float turn, int arg, int free); };
extern "C" { int LookTurn_IsInRange(float *); void LookTurn_StepYaw(float *, int, int, int); int LookAt_IsMotionAllowed(Bone *); int LookAt_IsBodyAllowed(Bone *); void *Model_FindBoneIndex(void *, int); void Model_GetBoneWorldMatrix(void *, void *, Mat *); IMat Actor_GetBodyMatrix(void *); float LookAt_GetMatrixYawDeg(Bone *, Mat *); double func_08988808(double); float Angle_Diff(float, float);
float Mat4_GetYaw(Mat *); int LookTurn_IsInRange(float *); void LookTurn_StepYaw(float *, int, int, int); float Mat4_GetPitch(Mat *); float Mat4_GetRoll(Mat *); void Vfpu_Mat4Identity(Mat *); void sceVfpuMatrix4RotX(Mat *, Mat *, float); void sceVfpuMatrix4RotY(Mat *, Mat *, float); void sceVfpuMatrix4RotZ(Mat *, Mat *, float); void func_08998C3C(Mat *, Mat *, float); void Model_SetBoneWorldMatrix(void *, void *, Mat *); void Model_RebuildBonesPruned(void *, int, const void *, int);
extern const char D_089A8568[1], D_089A8580[1]; }
inline float Round(float v) { return func_08988808(v + 0.5f); }
inline float Fabs(float v) { return __builtin_allegrex_abs_s(v); }
inline void Bone::Aim(float cur, float turn, int arg, int free) { f6C = cur; f78 = turn + cur; LookTurn_StepYaw(&f6C, arg, LookTurn_IsInRange(&f3C), free); }
extern "C" void LookAt_ApplyBody(Bone *o)
{
    if (!LookAt_IsMotionAllowed(o))
        return;
    if (!LookAt_IsBodyAllowed(o))
        return;
    int part = 2;
    Mat m, t;
    void *node = Model_FindBoneIndex(o->f4, part);
    if (0x40 & o->flags)
        Model_GetBoneWorldMatrix(o->f4, node, &m);
    else if (o->f8 && !(o->flags & 4)) {
        t.i = Actor_GetBodyMatrix(o->f8);
        IMat *p = &t.i;
        m.i = *p;
    } else
        Model_GetBoneWorldMatrix(o->f4, node, &m);
    float cur = LookAt_GetMatrixYawDeg(o, &m);
    float Aturn;
    bool free;
    if (Fabs(Angle_Diff(Round(o->f3C + o->f40), Round(cur))) - 30.0f <= 0.0f) {
        Aturn = 0.0f;
        free = !(o->flags & 4);
    } else {
        Mat w;
        Model_GetBoneWorldMatrix(o->f4, node, &w);
        float ang = 57.29578f * Mat4_GetYaw(&w);
        Aturn = Angle_Diff(Round(o->f3C + o->f40), Round(ang));
        float ab = Fabs(Aturn), lim = 30.0f, top = 60.0f;
        free = !(o->flags & 4);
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
    o->f6C = cur;
    int fr = free;
    o->f78 = Aturn + cur;
    LookTurn_StepYaw(&o->f6C, o->f64, LookTurn_IsInRange(&o->f3C), fr);
    if (Aturn != 0.0f) {
        if (++o->f22C > 0)
            o->f22C = 1;
    } else
        o->f22C = 0;
    if (o->f22C > 0) {
        float ry = (o->f6C + o->f70) * 0.017453292f;
        Vec4A pos = m.r.w;
        float rx = Mat4_GetPitch(&m);
        float rz = Mat4_GetRoll(&m);
        Vfpu_Mat4Identity(&m);
        sceVfpuMatrix4RotZ(&m, &m, rz);
        sceVfpuMatrix4RotX(&m, &m, rx);
        sceVfpuMatrix4RotY(&m, &m, ry);
        func_08998C3C(&m, &m, 0.01f);
        m.r.w = pos;
        Model_SetBoneWorldMatrix(o->f4, node, &m);
        if (o->f278 == 9)
            Model_RebuildBonesPruned(o->f4, part, D_089A8568, 6);
        else
            Model_RebuildBonesPruned(o->f4, part, D_089A8580, 1);
    }
}
