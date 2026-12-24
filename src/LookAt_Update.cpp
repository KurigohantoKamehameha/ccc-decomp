#include "game/vec.h"
#include "game/actor_motion.h"
struct __attribute__((aligned(16))) IMat { int m[16]; };
struct Mat { Vec4A x, y, z, w; };
struct Turn { float f0, f4; int f8; float fC; int limit, frame; float f18, f1C, f20; char p24[8]; };

extern "C" {
IMat Actor_GetBodyMatrix(int); void Model_GetWorldMatrixById(int, int, IMat *); float Mat4_GetPitch(IMat *); float Mat4_GetYaw(IMat *);
void LookAt_UpdateTarget(ActorMotion *, const Vec3WA *, const Vec3WA *); void LookAt_SetRange(ActorMotion *, float); void Vfpu_Mat4Identity(Mat *);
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
extern "C" void LookAt_Update(ActorMotion *o, const Vec3WA *pos, const Vec3WA *rot, float spd)
{
    if (o->f278 < 0)
        return;
    Vec3WA ang;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    Vec3WA dir;
    float yaw, pitch;
    IMat m;
    IMat t;
    if (o->model) {
        if (o->actor && !(o->flags & 4)) {
            t = Actor_GetBodyMatrix(o->actor);
            const IMat &q = t;
            m = q;
        } else
            Model_GetWorldMatrixById(o->model, 2, &m);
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
    if (o->state == 3)
        yaw = o->offset.x + o->target.x;
    else
        LookAt_GetAngle(0, ((Vec3WA *)&o->position), pos, rot, &yaw);
    bool en = false, en2;
    if (o->state != 3) {
        if (Angle_AbsDiff(o->offset.x, yaw) < 60.0f)
            en = true;
        else if (o->flags & 4)
            en = true;
    } else
        en = true;
    en2 = true;
    pitch = 0.0f;
    if (o->state == 3)
        pitch = o->offset.y + o->target.y;
    else {
        LookAt_GetAngle(1, ((Vec3WA *)&o->position), pos, rot, &pitch);
        pitch = Angle_Wrap360(pitch);
    }
    if (o->state != 3) {
        Vec3WA d;
        float dx = o->position.x - pos->x, dz = o->position.z - pos->z;
        d.x = dx;
        d.y = 0.0f;
        d.z = dz;
        float size = Sq(d);
        float lim = o->f23C && o->active ? 1000000.0f : o->rangeSq;
        if (size > lim || !o->f23D) {
            en = false;
            en2 = false;
        }
        if (!LookTurn_IsInRange(((Turn *)&o->y)) && !o->f23C) {
            en = false;
            en2 = false;
        }
    }
    if (o->state != 3) {
        if (Angle_IsFar(o->x.value, yaw, 1.0f) && en)
            o->x.value = yaw;
    } else
        o->x.value = yaw;
    bool keep = !(o->flags & 4);
    float dd = Angle_Diff(Angle_Wrap360(o->x.f0 + o->x.current), o->x.value);
    if (o->state != 3) {
        if (fabs(dd) > D_089A8560 || !en) {
            bool neg = dd < 0.0f;
            LookTurn_StepPitch(((Turn *)&o->x), !neg, en, keep);
        }
    } else {
        bool c = o->x.start > o->x.target;
        LookTurn_EasePitch(((Turn *)&o->x), !c, en);
    }
    o->y.value = pitch;
    {
        Vec3 a, b;
        a.x = 0.0f;
        a.y = 0.0f;
        a.z = -1.0f;
        if (o->state == 3) {
            a = Angle_RotateY(&a, o->y.base);
            b = Angle_RotateY(&a, Angle_Diff(o->y.value, o->y.base));
        } else {
            a = Angle_RotateY(&a, o->ownerRot.y);
            b.x = o->position.x - o->ownerPos.x;
            b.y = o->position.y - o->ownerPos.y;
            b.z = o->position.z - o->ownerPos.z;
        }
        bool free = !(o->flags & 4);
        int s = 0;
        if (!((a.z * b.x - a.x * b.z) < 0.0f))
            s = 1;
        if (o->state == 3)
            LookTurn_EaseYaw(((Turn *)&o->y), s, en2);
        else
            LookTurn_StepYaw(((Turn *)&o->y), s, en2, free);
    }
}
