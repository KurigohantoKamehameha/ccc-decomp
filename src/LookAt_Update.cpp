#include "game/vec.h"

struct __attribute__((aligned(16))) IMat { int m[16]; };
struct Mat { Vec4A x, y, z, w; };
struct Turn { float f0, f4; int f8; float fC; int limit, frame; float f18, f1C, f20; char p24[8]; };
struct O { int f0, f4, f8; Turn yaw; char p38[4]; Turn pitch; char p68[0x38]; Vec3WA pos, rot; char pC0[0x110]; float f1D0, f1D4; char p1D8[8]; Vec3WA f1E0; char p1F0[0x20]; float f210, f214; char p218[8]; int mode; char p224[0xC]; float f230; char p234[4]; int flags; unsigned char f23C, f23D; char p23E[3]; unsigned char f241; char p242[0x36]; int kind; };
extern "C" {
IMat Actor_GetBodyMatrix(int); void Model_GetWorldMatrixById(int, int, IMat *); float Mat4_GetPitch(IMat *); float Mat4_GetYaw(IMat *);
void LookAt_UpdateTarget(O *, const Vec3WA *, const Vec3WA *); void LookAt_SetRange(O *, float); void Vfpu_Mat4Identity(Mat *);
void sceVfpuMatrix4RotY(Mat *, Mat *, float); void func_08998BD4(Vec4A *, Mat *, Vec4A *);
void LookAt_GetAngle(int, const Vec3WA *, const Vec3WA *, const Vec3WA *, float *);
float Angle_AbsDiff(float, float); float Angle_Wrap360(float); int LookTurn_IsInRange(Turn *); bool Angle_IsFar(float, float, float);
float Angle_Diff(float, float); double fabs(double); extern const double D_089A8560; void LookTurn_StepPitch(Turn *, int, bool, bool); void LookTurn_EasePitch(Turn *, int, bool);
Vec3 Angle_RotateY(const Vec3 *, float); void LookTurn_EaseYaw(Turn *, int, bool); void LookTurn_StepYaw(Turn *, int, bool, bool);
}
inline float Sq(const Vec3WA &v) { return v.x * v.x + v.y * v.y + v.z * v.z; }
inline void Fwd(Vec3WA &v) { v.x = 0.0f; v.y = 0.0f; v.z = 1.0f; }
inline void RotFwd(Vec3WA &dir, const Vec3WA *rot) {
    Vec4A v; Mat m; v.x = 0.0f; v.y = 0.0f; v.z = 1.0f; v.w = 1.0f; Vec4A *q = &v;
    Vfpu_Mat4Identity(&m); sceVfpuMatrix4RotY(&m, &m, rot->y); func_08998BD4(q, &m, q);
    dir.x = v.x; dir.z = v.z;
}
extern "C" void LookAt_Update(O *o, const Vec3WA *pos, const Vec3WA *rot, float spd)
{
    if (o->kind < 0)
        return;
    Vec3WA ang;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    Vec3WA dir;
    float yaw, pitch;
    IMat m;
    IMat t;
    if (o->f4) {
        if (o->f8 && !(o->flags & 4)) {
            t = Actor_GetBodyMatrix(o->f8);
            const IMat &q = t;
            m = q;
        } else
            Model_GetWorldMatrixById(o->f4, 2, &m);
        ang.x = Mat4_GetPitch(&m);
        ang.y = Mat4_GetYaw(&m);
    }
    LookAt_UpdateTarget(o, pos, &ang);
    LookAt_SetRange(o, spd);
    Vec3WA *pd = &dir;
    Fwd(dir);
    {
        Vec4A v;
        Mat m;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 1.0f;
        v.w = 1.0f;
        Vec4A *q = &v;
        Vfpu_Mat4Identity(&m);
        sceVfpuMatrix4RotY(&m, &m, rot->y);
        func_08998BD4(q, &m, q);
        dir.x = v.x;
        dir.z = v.z;
    }
    yaw = 0.0f;
    if (o->mode == 3)
        yaw = o->f1D0 + o->f210;
    else
        LookAt_GetAngle(0, &o->f1E0, pos, rot, &yaw);
    bool en = false, en2;
    if (o->mode != 3) {
        if (Angle_AbsDiff(o->f1D0, yaw) < 60.0f)
            en = true;
        else if (o->flags & 4)
            en = true;
    } else
        en = true;
    en2 = true;
    pitch = 0.0f;
    if (o->mode == 3)
        pitch = o->f1D4 + o->f214;
    else {
        LookAt_GetAngle(1, &o->f1E0, pos, rot, &pitch);
        pitch = Angle_Wrap360(pitch);
    }
    if (o->mode != 3) {
        Vec3WA d;
        float dx = o->f1E0.x - pos->x, dz = o->f1E0.z - pos->z;
        d.x = dx;
        d.y = 0.0f;
        d.z = dz;
        float size = Sq(d);
        float lim = o->f23C && o->f241 ? 1000000.0f : o->f230;
        if (size > lim || !o->f23D) {
            en = false;
            en2 = false;
        }
        if (!LookTurn_IsInRange(&o->pitch) && !o->f23C) {
            en = false;
            en2 = false;
        }
    }
    if (o->mode != 3) {
        if (Angle_IsFar(o->yaw.fC, yaw, 1.0f) && en)
            o->yaw.fC = yaw;
    } else
        o->yaw.fC = yaw;
    bool keep = !(o->flags & 4);
    float dd = Angle_Diff(Angle_Wrap360(o->yaw.f0 + o->yaw.f4), o->yaw.fC);
    if (o->mode != 3) {
        if (fabs(dd) > D_089A8560 || !en) {
            bool neg = dd < 0.0f;
            LookTurn_StepPitch(&o->yaw, !neg, en, keep);
        }
    } else {
        bool c = o->yaw.f18 > o->yaw.f1C;
        LookTurn_EasePitch(&o->yaw, !c, en);
    }
    o->pitch.fC = pitch;
    {
        Vec3 a, b;
        a.x = 0.0f;
        a.y = 0.0f;
        a.z = -1.0f;
        if (o->mode == 3) {
            a = Angle_RotateY(&a, o->pitch.f20);
            b = Angle_RotateY(&a, Angle_Diff(o->pitch.fC, o->pitch.f20));
        } else {
            a = Angle_RotateY(&a, o->rot.y);
            b.x = o->f1E0.x - o->pos.x;
            b.y = o->f1E0.y - o->pos.y;
            b.z = o->f1E0.z - o->pos.z;
        }
        bool free = !(o->flags & 4);
        int s = 0;
        if (!((a.z * b.x - a.x * b.z) < 0.0f))
            s = 1;
        if (o->mode == 3)
            LookTurn_EaseYaw(&o->pitch, s, en2);
        else
            LookTurn_StepYaw(&o->pitch, s, en2, free);
    }
}
