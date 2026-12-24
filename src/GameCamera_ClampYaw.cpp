#include "game/game_camera.h"
#include "game/vec_ops.h"

struct Mat {
    Vec4A r[4];
};

extern "C" {
void Vfpu_Mat4Identity(Mat *);
void sceVfpuMatrix4RotX(Mat *, Mat *, float);
void sceVfpuMatrix4RotY(Mat *, Mat *, float);
void Vfpu_Mat4Translate(Mat *, Mat *, Vec4A *);
void Vfpu_Mat4TransformVec4(Vec4A *, Mat *, Vec4A *);
void *memcpy(void *, const void *, unsigned);
double fabs(double);
float sceVfpuScalarAtan2(float, float);
}

inline float WL(float a)
{
    if (a < -3.1415927f)
        a += 6.2831855f;
    return a;
}

inline float Wrap(float a)
{
    if (a > 3.1415927f)
        a -= 6.2831855f;
    else
        a = WL(a);
    return a;
}

extern "C" {
float Vec3_GetPitch(Vec3WA *);
float Vec3_GetYaw(Vec3WA *);
extern const double D_089B0358;
}

inline void Apply(Vec3WA &v, Mat &m)
{
    Vec4A r, q;
    q.x = v.x;
    q.y = v.y;
    q.z = v.z;
    q.w = 1.0f;
    Vfpu_Mat4TransformVec4(&r, &m, &q);
    if (r.w != 0.0f) {
        v.x = r.x / r.w;
        v.y = r.y / r.w;
        v.z = r.z / r.w;
    } else {
        v.x = r.x;
        v.y = r.y;
        v.z = r.z;
    }
}

extern "C" void GameCamera_ClampYaw(GameCamera *camera, Vec3WA *out)
{
    float lo = camera->yawMin, hi = camera->yawMax;
    if (lo == 0.0f && 360.0f == hi)
        return;
    Vec3WA t, n;
    Mat m;
    Vec3WA fwd, d;
    Vec3WA *pt = &t;
    fwd.y = fwd.x = 0.0f;
    fwd.z = 1.0f;
    float s_lo2 = 0.017453292f * lo;
    float hi2 = hi * 0.017453292f;
    pt = &fwd;
    Sub(t, *out, camera->eye);
    d = t;
    float len = Length(d);
    Normalize(t, d);
    d = t;
    float rx = Vec3_GetPitch((&d));
    float a_ry = Vec3_GetYaw(&d);
    if (a_ry < 0.0f)
        a_ry = D_089B0358 - fabs(a_ry);
    if (a_ry >= hi2)
        a_ry = hi2;
    else if (s_lo2 > a_ry)
        a_ry = s_lo2;
    a_ry = Wrap(a_ry);
    Vfpu_Mat4Identity(&m);
    sceVfpuMatrix4RotX(&m, &m, rx);
    sceVfpuMatrix4RotY(&m, &m, a_ry);
    Apply(fwd, m);
    Scale(n, *pt, len);
    Add(t, camera->eye, n);
    *out = t;
}
