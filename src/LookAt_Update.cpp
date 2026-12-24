#include "game/vec.h"
#include "game/actor_motion.h"

struct __attribute__((aligned(16))) IMat {
    int m[16];
};

struct Mat {
    Vec4A x, y, z, w;
};

struct Turn {
    float f0, f4;
    int f8;
    float fC;
    int limit, frame;
    float f18, f1C, f20;
    char p24[8];
};

extern "C" {
IMat Actor_GetBodyMatrix(int);
void Model_GetWorldMatrixById(int, int, IMat *);
float Mat4_GetPitch(IMat *);
float Mat4_GetYaw(IMat *);
void LookAt_UpdateTarget(ActorMotion *, const Vec3WA *, const Vec3WA *);
void LookAt_SetRange(ActorMotion *, float);
void Vfpu_Mat4Identity(Mat *);
void sceVfpuMatrix4RotY(Mat *, Mat *, float);
void Vfpu_Mat4TransformVec4(Vec4A *, Mat *, Vec4A *);
void LookAt_GetAngle(int, const Vec3WA *, const Vec3WA *, const Vec3WA *, float *);
float Angle_AbsDiff(float, float);
float Angle_Wrap360(float);
int LookTurn_IsInRange(Turn *);
bool Angle_IsFar(float, float, float);
float Angle_Diff(float, float);
double fabs(double);
extern const double D_089A8560;
void LookTurn_StepPitch(Turn *, int, bool, bool);
void LookTurn_EasePitch(Turn *, int, bool);
Vec3 Angle_RotateY(const Vec3 *, float);
void LookTurn_EaseYaw(Turn *, int, bool);
void LookTurn_StepYaw(Turn *, int, bool, bool);
}

inline float Sq(const Vec3WA &v)
{
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

inline void Fwd(Vec3WA &v)
{
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 1.0f;
}

inline void RotFwd(Vec3WA &dir, const Vec3WA *rot)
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
    Vfpu_Mat4TransformVec4(q, &m, q);
    dir.x = v.x;
    dir.z = v.z;
}

extern "C" void LookAt_Update(ActorMotion *motion, const Vec3WA *pos, const Vec3WA *rot, float spd)
{
    if (motion->charaId < 0)
        return;
    Vec3WA ang;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    Vec3WA dir;
    float yaw, pitch;
    IMat m;
    IMat t;
    if (motion->model) {
        if (motion->actor && !(motion->flags & 4)) {
            t = Actor_GetBodyMatrix(motion->actor);
            const IMat &q = t;
            m = q;
        } else
            Model_GetWorldMatrixById(motion->model, 2, &m);
        ang.x = Mat4_GetPitch(&m);
        ang.y = Mat4_GetYaw(&m);
    }
    LookAt_UpdateTarget(motion, pos, &ang);
    LookAt_SetRange(motion, spd);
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
        Vfpu_Mat4TransformVec4(q, &m, q);
        dir.x = v.x;
        dir.z = v.z;
    }
    yaw = 0.0f;
    if (motion->state == 3)
        yaw = motion->offset.x + motion->target.x;
    else
        LookAt_GetAngle(0, (Vec3WA *)&motion->position, pos, rot, &yaw);
    bool en = false, en2;
    if (motion->state != 3) {
        if (Angle_AbsDiff(motion->offset.x, yaw) < 60.0f)
            en = true;
        else if (motion->flags & 4)
            en = true;
    } else
        en = true;
    en2 = true;
    pitch = 0.0f;
    if (motion->state == 3)
        pitch = motion->offset.y + motion->target.y;
    else {
        LookAt_GetAngle(1, (Vec3WA *)&motion->position, pos, rot, &pitch);
        pitch = Angle_Wrap360(pitch);
    }
    if (motion->state != 3) {
        Vec3WA d;
        float dx = motion->position.x - pos->x, dz = motion->position.z - pos->z;
        d.x = dx;
        d.y = 0.0f;
        d.z = dz;
        float size = Sq(d);
        float lim = motion->ignoreRange && motion->active ? 1000000.0f : motion->rangeSq;
        if (size > lim || !motion->hasTarget) {
            en = false;
            en2 = false;
        }
        if (!LookTurn_IsInRange((Turn *)&motion->y) && !motion->ignoreRange) {
            en = false;
            en2 = false;
        }
    }
    if (motion->state != 3) {
        if (Angle_IsFar(motion->x.goal, yaw, 1.0f) && en)
            motion->x.goal = yaw;
    } else
        motion->x.goal = yaw;
    bool keep = !(motion->flags & 4);
    float dd = Angle_Diff(Angle_Wrap360(motion->x.origin + motion->x.current), motion->x.goal);
    if (motion->state != 3) {
        if (fabs(dd) > D_089A8560 || !en) {
            bool neg = dd < 0.0f;
            LookTurn_StepPitch((Turn *)&motion->x, !neg, en, keep);
        }
    } else {
        bool c = motion->x.start > motion->x.target;
        LookTurn_EasePitch((Turn *)&motion->x, !c, en);
    }
    motion->y.goal = pitch;
    {
        Vec3 a, b;
        a.x = 0.0f;
        a.y = 0.0f;
        a.z = -1.0f;
        if (motion->state == 3) {
            a = Angle_RotateY(&a, motion->y.base);
            b = Angle_RotateY(&a, Angle_Diff(motion->y.goal, motion->y.base));
        } else {
            a = Angle_RotateY(&a, motion->ownerRot.y);
            b.x = motion->position.x - motion->ownerPos.x;
            b.y = motion->position.y - motion->ownerPos.y;
            b.z = motion->position.z - motion->ownerPos.z;
        }
        bool free = !(motion->flags & 4);
        int s = 0;
        if (!((a.z * b.x - a.x * b.z) < 0.0f))
            s = 1;
        if (motion->state == 3)
            LookTurn_EaseYaw((Turn *)&motion->y, s, en2);
        else
            LookTurn_StepYaw((Turn *)&motion->y, s, en2, free);
    }
}
