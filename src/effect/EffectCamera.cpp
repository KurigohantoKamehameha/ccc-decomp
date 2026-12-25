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
        Mat4 *projection = &(*(Mat4 *)&g_Camera->camera.projection);
        out->m[0] = projection->m[0];
        out->m[1] = projection->m[1];
        out->m[2] = projection->m[2];
        out->m[3] = projection->m[3];
        out->m[4] = projection->m[4];
        out->m[5] = projection->m[5];
        out->m[6] = projection->m[6];
        out->m[7] = projection->m[7];
        out->m[8] = projection->m[8];
        out->m[9] = projection->m[9];
        out->m[10] = projection->m[10];
        out->m[11] = projection->m[11];
        out->m[12] = projection->m[12];
        out->m[13] = projection->m[13];
        out->m[14] = projection->m[14];
        out->m[15] = projection->m[15];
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

void *EffectCamera_GetView(void *out)
{
    if (((S2 *)out) == 0) {
        return 0;
    }
    if ((*(int *)&g_Camera) == 0) {
        return 0;
    }
    S1 *view = (S1 *)Camera_GetView((Camera *)((*(int *)&g_Camera) + 80));
    ((S2 *)out)->m00 = view->m00;
    ((S2 *)out)->m01 = view->m01;
    ((S2 *)out)->m02 = view->m02;
    ((S2 *)out)->m03 = view->m03;
    ((S2 *)out)->m10 = view->m10;
    ((S2 *)out)->m11 = view->m11;
    ((S2 *)out)->m12 = view->m12;
    ((S2 *)out)->m13 = view->m13;
    ((S2 *)out)->m20 = view->m20;
    ((S2 *)out)->m21 = view->m21;
    ((S2 *)out)->m22 = view->m22;
    ((S2 *)out)->m23 = view->m23;
    ((S2 *)out)->m30 = view->m30;
    ((S2 *)out)->m31 = view->m31;
    ((S2 *)out)->m32 = view->m32;
    ((S2 *)out)->m33 = view->m33;
    return ((S2 *)out);
}

Vec4 *EffectCamera_GetVec2B0(Vec4 *out)
{
    if (out && g_Camera) {
        struct Vec4 *viewport = &(*(Vec4 *)&g_Camera->camera.viewportX);
        out->x = viewport->x;
        out->y = viewport->y;
        out->z = viewport->z;
        out->w = viewport->w;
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

float EffectCamera_LoadNear(float *out)
{
    if (!(g_Camera == 0)) {
        ((LoadNearView *)out)->nearPlane = g_Camera->camera.zNear;
    }
    return ((LoadNearView *)out)->nearPlane;
}

struct LoadFarView;

struct LoadFarView {
    float farPlane;
};

float EffectCamera_LoadFar(float *out)
{
    if (!(g_Camera == 0)) {
        ((LoadFarView *)out)->farPlane = g_Camera->camera.zFar;
    }
    return ((LoadFarView *)out)->farPlane;
}

Vec3 *EffectCamera_GetEye(Vec3 *out)
{
    if (out && g_Camera) {
        Vec3 eye;
        Vec3 *eyePtr = &eye;
        eye.x = g_Camera->eye.x;
        eye.y = g_Camera->eye.y;
        eye.z = g_Camera->eye.z;
        out->x = eyePtr->x;
        out->y = eyePtr->y;
        out->z = eyePtr->z;
        return out;
    }
    return 0;
}

Vec3 *EffectCamera_GetTarget(Vec3 *out)
{
    if (out && g_Camera) {
        Vec3 target;
        Vec3 *targetPtr = &target;
        target.x = g_Camera->target.x;
        target.y = g_Camera->target.y;
        target.z = g_Camera->target.z;
        out->x = targetPtr->x;
        out->y = targetPtr->y;
        out->z = targetPtr->z;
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
    Vec4A viewPos;
    viewPos.x = in->x;
    viewPos.y = in->y;
    viewPos.z = in->z;
    Vfpu_Mat4Mul((Mat4 *)&view, EffectCamera_GetView(&proj), (Mat4 *)&view);
    Vec3 projected;
    projected.x = viewPos.x;
    projected.y = viewPos.y;
    projected.z = viewPos.z;
    if (projected.z == 0.0f)
        return 0;
    float invNegZ = 1.0f / -projected.z;
    Mat4_TransformPoint(
        (float *)&projected, (const float *)&projected, (const float *)EffectCamera_GetProjection(&cam));
    Vfpu_Vec3Scale(&projected, &projected, invNegZ);
    out->x = (projected.x * 0.5f + 0.5f) * 480.0f;
    out->y = (projected.y * -0.5f + 0.5f) * 272.0f;
    out->z = (projected.z + 1.0f) * 16777215.0f;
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

Mat44 *EffectCamera_GetBasis(Mat44 *out)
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
    if (!out)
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
        struct Vec3 *tmpPtr = &tmp;
        tmp.x = diff.x;
        tmp.y = diff.y;
        tmp.z = diff.z;
        zaxis = *tmpPtr;
    }
    Vfpu_Vec3Sub(&zaxis, &target, &pos);
    Vfpu_Vec3Normalize(&zaxis, &zaxis);
    Vfpu_Vec3Cross(&xaxis, &up, &zaxis);
    Vfpu_Vec3Normalize(&xaxis, &xaxis);
    Vfpu_Vec3Cross(&yaxis, &zaxis, &xaxis);
    Vfpu_Vec3Normalize(&yaxis, &yaxis);
    out->m[0][0] = xaxis.x;
    out->m[0][1] = xaxis.y;
    out->m[0][2] = xaxis.z;
    out->m[0][3] = 0.0f;
    out->m[1][0] = yaxis.x;
    out->m[1][1] = yaxis.y;
    out->m[1][2] = yaxis.z;
    out->m[1][3] = 0.0f;
    out->m[2][0] = zaxis.x;
    out->m[2][1] = zaxis.y;
    out->m[2][2] = zaxis.z;
    out->m[2][3] = 0.0f;
    out->m[3][0] = target.x;
    out->m[3][1] = target.y;
    out->m[3][2] = target.z;
    out->m[3][3] = 1.0f;
    return out;
}
