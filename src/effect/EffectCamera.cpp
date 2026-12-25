#include "game/camera_funcs.h"
#include "game/camera_globals.h"
#include "game/effect_camera_funcs.h"
#include "game/game_camera.h"
#include "game/game_camera_funcs.h"
#include "game/mat4_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

Mat4 *EffectCamera_GetProjection(Mat4 *out)
{
    if (out && g_Camera) {
        Mat4 *s = &(*(Mat4 *)&g_Camera->camera.projection);
        out->m[0] = s->m[0];
        out->m[1] = s->m[1];
        out->m[2] = s->m[2];
        out->m[3] = s->m[3];
        out->m[4] = s->m[4];
        out->m[5] = s->m[5];
        out->m[6] = s->m[6];
        out->m[7] = s->m[7];
        out->m[8] = s->m[8];
        out->m[9] = s->m[9];
        out->m[10] = s->m[10];
        out->m[11] = s->m[11];
        out->m[12] = s->m[12];
        out->m[13] = s->m[13];
        out->m[14] = s->m[14];
        out->m[15] = s->m[15];
        return out;
    }
    return 0;
}

struct S2;
struct S1;

struct S2 {
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
    float m30;
    float m31;
    float m32;
    float m33;
};

struct S1 {
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
    float m30;
    float m31;
    float m32;
    float m33;
};

void *EffectCamera_GetView(void *p0)
{
    if (((S2 *)p0) == 0) {
        return 0;
    }
    if ((*(int *)&g_Camera) == 0) {
        return 0;
    }
    S1 *r0 = (S1 *)Camera_GetView((Camera *)((*(int *)&g_Camera) + 80));
    ((S2 *)p0)->m00 = r0->m00;
    ((S2 *)p0)->m01 = r0->m01;
    ((S2 *)p0)->m02 = r0->m02;
    ((S2 *)p0)->m03 = r0->m03;
    ((S2 *)p0)->m10 = r0->m10;
    ((S2 *)p0)->m11 = r0->m11;
    ((S2 *)p0)->m12 = r0->m12;
    ((S2 *)p0)->m13 = r0->m13;
    ((S2 *)p0)->m20 = r0->m20;
    ((S2 *)p0)->m21 = r0->m21;
    ((S2 *)p0)->m22 = r0->m22;
    ((S2 *)p0)->m23 = r0->m23;
    ((S2 *)p0)->m30 = r0->m30;
    ((S2 *)p0)->m31 = r0->m31;
    ((S2 *)p0)->m32 = r0->m32;
    ((S2 *)p0)->m33 = r0->m33;
    return ((S2 *)p0);
}

Vec4 *EffectCamera_GetVec2B0(Vec4 *out)
{
    if (out && g_Camera) {
        struct Vec4 *s = &(*(Vec4 *)&g_Camera->camera.viewportX);
        out->x = s->x;
        out->y = s->y;
        out->z = s->z;
        out->w = s->w;
        return out;
    }
    return 0;
}

float EffectCamera_GetFov(void)
{
    if (g_Camera != 0) {
        return GameCamera_GetFov((GameCamera *)g_Camera);
    }
    return 0.0f;
}

float EffectCamera_GetNear(void)
{
    if (!(g_Camera == 0)) {
        return g_Camera->camera.zNear;
    }
    return 0.0f;
}

struct LoadNearView;

struct LoadNearView {
    float nearPlane;
};

float EffectCamera_LoadNear(float *p0)
{
    if (!(g_Camera == 0)) {
        ((LoadNearView *)p0)->nearPlane = g_Camera->camera.zNear;
    }
    return ((LoadNearView *)p0)->nearPlane;
}

struct LoadFarView;

struct LoadFarView {
    float farPlane;
};

float EffectCamera_LoadFar(float *p0)
{
    if (!(g_Camera == 0)) {
        ((LoadFarView *)p0)->farPlane = g_Camera->camera.zFar;
    }
    return ((LoadFarView *)p0)->farPlane;
}

Vec3 *EffectCamera_GetEye(Vec3 *out)
{
    if (out && g_Camera) {
        Vec3 v;
        Vec3 *pv = &v;
        v.x = g_Camera->eye.x;
        v.y = g_Camera->eye.y;
        v.z = g_Camera->eye.z;
        out->x = pv->x;
        out->y = pv->y;
        out->z = pv->z;
        return out;
    }
    return 0;
}

Vec3 *EffectCamera_GetTarget(Vec3 *out)
{
    if (out && g_Camera) {
        Vec3 v;
        Vec3 *pv = &v;
        v.x = g_Camera->target.x;
        v.y = g_Camera->target.y;
        v.z = g_Camera->target.z;
        out->x = pv->x;
        out->y = pv->y;
        out->z = pv->z;
        return out;
    }
    return 0;
}

struct __attribute__((aligned(16))) M3 {
    float m[12];
};

Vec3 *EffectCamera_ProjectPoint(Vec3 *out, Vec3 *in)
{
    Mat4 proj;
    Mat4 cam;
    M3 view;
    Vfpu_Mat4Identity((Mat4 *)&view);
    Vec4A p;
    p.x = in->x;
    p.y = in->y;
    p.z = in->z;
    Vfpu_Mat4Mul((Mat4 *)&view, EffectCamera_GetView(&proj), (Mat4 *)&view);
    Vec3 q;
    q.x = p.x;
    q.y = p.y;
    q.z = p.z;
    if (q.z == 0.0f)
        return 0;
    float w = 1.0f / -q.z;
    Mat4_TransformPoint((float *)&q, (const float *)&q, (const float *)EffectCamera_GetProjection(&cam));
    Vfpu_Vec3Scale(&q, &q, w);
    out->x = (q.x * 0.5f + 0.5f) * 480.0f;
    out->y = (q.y * -0.5f + 0.5f) * 272.0f;
    out->z = (q.z + 1.0f) * 16777215.0f;
    return out;
}

struct Cam {
    char pad0[0x330];
    struct Vec3 pos;
    int pad33C;
    struct Vec3 target;
    int pad34C;
    struct Vec3 up;
};

Mat44 *EffectCamera_GetBasis(Mat44 *a0)
{
    struct Vec3 tmp;
    struct Vec4A target;
    struct Vec4A pos;
    struct Vec4A up;
    struct Vec3 zaxis;
    struct Vec3 yaxis;
    struct Vec3 xaxis;
    struct Vec4A diff;
    struct Cam *cam;
    if (!a0)
        return 0;
    cam = (Cam *)g_Camera;
    if (!cam)
        return 0;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 0.0f;
    target.w = 1.0f;
    tmp.x = cam->target.x;
    tmp.y = cam->target.y;
    tmp.z = cam->target.z;
    target.x = tmp.x;
    tmp.x = cam->target.x;
    tmp.y = cam->target.y;
    tmp.z = cam->target.z;
    target.y = tmp.y;
    tmp.x = cam->target.x;
    tmp.y = cam->target.y;
    tmp.z = cam->target.z;
    target.z = tmp.z;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    pos.w = 1.0f;
    tmp.x = cam->pos.x;
    tmp.y = cam->pos.y;
    tmp.z = cam->pos.z;
    pos.x = tmp.x;
    tmp.x = cam->pos.x;
    tmp.y = cam->pos.y;
    tmp.z = cam->pos.z;
    pos.y = tmp.y;
    tmp.x = cam->pos.x;
    tmp.y = cam->pos.y;
    tmp.z = cam->pos.z;
    pos.z = tmp.z;
    up.x = 0.0f;
    up.y = 0.0f;
    up.z = 0.0f;
    up.w = 1.0f;
    tmp.x = cam->up.x;
    tmp.y = cam->up.y;
    tmp.z = cam->up.z;
    up.x = tmp.x;
    tmp.x = cam->up.x;
    tmp.y = cam->up.y;
    tmp.z = cam->up.z;
    up.y = tmp.y;
    tmp.x = cam->up.x;
    tmp.y = cam->up.y;
    tmp.z = cam->up.z;
    up.z = tmp.z;
    Vfpu_Vec3Sub(&diff, &cam->pos, &cam->target);
    {
        struct Vec3 *pt = &tmp;
        tmp.x = diff.x;
        tmp.y = diff.y;
        tmp.z = diff.z;
        zaxis = *pt;
    }
    Vfpu_Vec3Sub(&zaxis, &target, &pos);
    Vfpu_Vec3Normalize(&zaxis, &zaxis);
    Vfpu_Vec3Cross(&xaxis, &up, &zaxis);
    Vfpu_Vec3Normalize(&xaxis, &xaxis);
    Vfpu_Vec3Cross(&yaxis, &zaxis, &xaxis);
    Vfpu_Vec3Normalize(&yaxis, &yaxis);
    a0->m[0][0] = xaxis.x;
    a0->m[0][1] = xaxis.y;
    a0->m[0][2] = xaxis.z;
    a0->m[0][3] = 0.0f;
    a0->m[1][0] = yaxis.x;
    a0->m[1][1] = yaxis.y;
    a0->m[1][2] = yaxis.z;
    a0->m[1][3] = 0.0f;
    a0->m[2][0] = zaxis.x;
    a0->m[2][1] = zaxis.y;
    a0->m[2][2] = zaxis.z;
    a0->m[2][3] = 0.0f;
    a0->m[3][0] = target.x;
    a0->m[3][1] = target.y;
    a0->m[3][2] = target.z;
    a0->m[3][3] = 1.0f;
    return a0;
}
