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
        Mat4 *projection = (Mat4 *)&g_Camera->camera.projection;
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

void *EffectCamera_GetView(void *out)
{
    if (!out || !g_Camera) {
        return 0;
    }
    Mat4 *view = (Mat4 *)Camera_GetView(&g_Camera->camera);
    ((Mat4 *)out)->m[0] = view->m[0];
    ((Mat4 *)out)->m[1] = view->m[1];
    ((Mat4 *)out)->m[2] = view->m[2];
    ((Mat4 *)out)->m[3] = view->m[3];
    ((Mat4 *)out)->m[4] = view->m[4];
    ((Mat4 *)out)->m[5] = view->m[5];
    ((Mat4 *)out)->m[6] = view->m[6];
    ((Mat4 *)out)->m[7] = view->m[7];
    ((Mat4 *)out)->m[8] = view->m[8];
    ((Mat4 *)out)->m[9] = view->m[9];
    ((Mat4 *)out)->m[10] = view->m[10];
    ((Mat4 *)out)->m[11] = view->m[11];
    ((Mat4 *)out)->m[12] = view->m[12];
    ((Mat4 *)out)->m[13] = view->m[13];
    ((Mat4 *)out)->m[14] = view->m[14];
    ((Mat4 *)out)->m[15] = view->m[15];
    return out;
}

Vec4 *EffectCamera_GetViewport(Vec4 *out)
{
    if (out && g_Camera) {
        Vec4 *viewport = (Vec4 *)&g_Camera->camera.viewportX;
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

float EffectCamera_LoadNear(float *out)
{
    if (g_Camera) {
        *out = g_Camera->camera.zNear;
    }
    return *out;
}

float EffectCamera_LoadFar(float *out)
{
    if (g_Camera) {
        *out = g_Camera->camera.zFar;
    }
    return *out;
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
#ifdef CCC_PORT
    // The position is the last row of the matrix. The original relies on the two being neighbours.
    struct {
        M3 view;
        Vec4A viewPos;
    } whole;

    M3 &view = whole.view;
    Vec4A &viewPos = whole.viewPos;
    Vfpu_Mat4Identity((Mat4 *)&view);
#else
    M3 view;
    Vfpu_Mat4Identity((Mat4 *)&view);
    Vec4A viewPos;
#endif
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

Mat44 *EffectCamera_GetBasis(Mat44 *out)
{
    struct Vec3 tmp;
    struct Vec4A eye;
    struct Vec4A target;
    struct Vec4A up;
    struct Vec3 zaxis;
    struct Vec3 yaxis;
    struct Vec3 xaxis;
    struct Vec4A diff;
    GameCamera *cam;
    if (!out)
        return 0;
    cam = g_Camera;
    if (!cam)
        return 0;
    eye.x = 0.0f;
    eye.y = 0.0f;
    eye.z = 0.0f;
    eye.w = 1.0f;
    tmp.x = cam->eye.x;
    tmp.y = cam->eye.y;
    tmp.z = cam->eye.z;
    eye.x = tmp.x;
    tmp.x = cam->eye.x;
    tmp.y = cam->eye.y;
    tmp.z = cam->eye.z;
    eye.y = tmp.y;
    tmp.x = cam->eye.x;
    tmp.y = cam->eye.y;
    tmp.z = cam->eye.z;
    eye.z = tmp.z;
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
    Vfpu_Vec3Sub(&diff, &cam->target, &cam->eye);
    {
        struct Vec3 *tmpPtr = &tmp;
        tmp.x = diff.x;
        tmp.y = diff.y;
        tmp.z = diff.z;
        zaxis = *tmpPtr;
    }
    Vfpu_Vec3Sub(&zaxis, &eye, &target);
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
    out->m[3][0] = eye.x;
    out->m[3][1] = eye.y;
    out->m[3][2] = eye.z;
    out->m[3][3] = 1.0f;
    return out;
}
