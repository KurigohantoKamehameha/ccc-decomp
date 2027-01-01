#include "game/addr.h"
#include "game/effect.h"
#include "game/effect_camera_funcs.h"
#include "game/effect_context_funcs.h"
#include "game/effect_context_globals.h"
#include "game/effect_view.h"
#include "game/force_anim_globals.h"
#include "game/math_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

void EffectContext_SetEffect(Addr effect)
{
    g_EffectContext.effect = effect;
}

void EffectContext_UpdateInverse(void)
{
    Vfpu_Mat4InverseRigid(
        (Mat4A *)&g_EffectContext.inverse, (Mat4A *)&((Effect *)AS_POINTER(g_EffectContext.effect))->world);
}

void EffectContext_UpdateWorldView(void)
{
    char buf[0x40];
    void *view = EffectCamera_GetView(buf);
    Vfpu_Mat4Mul(&g_EffectContext.worldView, view, &((Effect *)AS_POINTER(g_EffectContext.effect))->world);
}

void EffectContext_BeginUpdateStub(void)
{
}

void EffectContext_Init(void)
{
    Mat4 *matrices = ((Mat4 *)&g_EffectContext);
    Mat4 *rotX, *rotY;
    Vfpu_Mat4Identity(&matrices[0]);
    Vfpu_Mat4Identity(&matrices[1]);
    rotX = &matrices[2];
    Vfpu_Mat4Identity(rotX);
    rotY = &matrices[3];
    Vfpu_Mat4Identity(rotY);
    sceVfpuMatrix4RotX(rotX, rotX, Math_DegToRad(-90.0f));
    sceVfpuMatrix4RotY(rotY, rotY, Math_DegToRad(90.0f));
}

void EffectContext_BeginUpdate(Effect *effect)
{
    EffectContext_SetEffect((Addr)effect);
    EffectContext_UpdateInverse();
    EffectContext_BeginUpdateStub();
}

void EffectContext_BeginDraw(Effect *effect)
{
    EffectContext_SetEffect((Addr)effect);
    EffectContext_UpdateWorldView();
}

void EffectContext_UpdateFrustum(void)
{
    Mat44A viewMatrix;
    Vec3 eye;
    Vec3 at;
    Vec3 dir;
    Vec4A vp;
    Vec3 corners[4];
    float aspect;
    float height;
    float width;
    int i;
    EffectCamera_GetView(&viewMatrix);
    Vfpu_Mat4InverseRigid((Mat4A *)&g_EffectContext.view, (Mat4A *)&viewMatrix);
    g_EffectContext.view.m[12] = 0.0f;
    g_EffectContext.view.m[13] = 0.0f;
    g_EffectContext.view.m[14] = 0.0f;
    g_EffectContext.view.m[15] = 1.0f;
    EffectCamera_GetEye(&eye);
    EffectCamera_GetTarget(&at);
    Vfpu_Vec3Sub(&dir, &at, &eye);
    Vfpu_Mat4Identity(&g_EffectContext.rotation);
    if (dir.x > 0.0f) {
        sceVfpuMatrix4RotY(&g_EffectContext.rotation, &g_EffectContext.rotation,
            -sceVfpuScalarAtan(dir.z / dir.x) - D_08A1F750 * 0.5f);
    } else if (dir.x < 0.0f) {
        sceVfpuMatrix4RotY(
            &g_EffectContext.rotation, &g_EffectContext.rotation, D_08A1F750 * 0.5f - sceVfpuScalarAtan(dir.z / dir.x));
    }
    g_EffectContext.rotation.m[12] = 0.0f;
    g_EffectContext.rotation.m[13] = 0.0f;
    g_EffectContext.rotation.m[14] = 0.0f;
    g_EffectContext.rotation.m[15] = 1.0f;
    g_EffectContext.distance = EffectCamera_GetNear();
    g_EffectContext.depth = 100.0f;
    EffectCamera_GetViewport((Vec4 *)&vp);
    aspect = vp.z / vp.w;
    height = Vfpu_Tanf(EffectCamera_GetFov() * 1.5f * 0.5f) * 100.0f;
    width = -(height / aspect);
    height = -height;
    Vfpu_Vec3Set(&corners[0], g_EffectContext.distance, 0.0f, height);
    Vfpu_Vec3Set(&corners[1], -g_EffectContext.distance, 0.0f, height);
    Vfpu_Vec3Set(&corners[2], 0.0f, -g_EffectContext.distance, width);
    Vfpu_Vec3Set(&corners[3], 0.0f, g_EffectContext.distance, width);
    for (i = 0; i < 4; i++)
        Vfpu_Vec3Set(&g_EffectContext.corners[i], corners[i].x, corners[i].y, corners[i].z);
}

bool EffectContext_IsOutsideView(float x, float y, float z, float radius)
{
    Vec3 point;
    Vec3 normal;
    float depth;
    point.x = x;
    point.y = y;
    point.z = z;
    depth = radius - z;
    if (depth < g_EffectContext.distance)
        return true;
    if (!(depth <= g_EffectContext.depth))
        return true;
    normal = g_EffectContext.corners[0];
    Vfpu_Vec3Normalize(&normal, &normal);
    if (Vfpu_Vec3Dot(&normal, &point) < -radius)
        return true;
    normal = g_EffectContext.corners[1];
    Vfpu_Vec3Normalize(&normal, &normal);
    if (Vfpu_Vec3Dot(&normal, &point) < -radius)
        return true;
    normal = g_EffectContext.corners[2];
    Vfpu_Vec3Normalize(&normal, &normal);
    if (Vfpu_Vec3Dot(&normal, &point) < -radius)
        return true;
    normal = g_EffectContext.corners[3];
    Vfpu_Vec3Normalize(&normal, &normal);
    if (Vfpu_Vec3Dot(&normal, &point) < -radius)
        return true;
    return false;
}

void EffectContext_ClearCounters(void)
{
    g_EffectContext.counterA = 0;
    g_EffectContext.counterB = 0;
    g_EffectContext.counterC = 0;
}

void *EffectContext_GetInverseView(void)
{
    return &g_EffectContext.view;
}

void *EffectContext_GetUprightRotation(void)
{
    return &g_EffectContext.rotation;
}

void *EffectContext_GetRotX(void)
{
    return &g_EffectContext.rotX;
}

void *EffectContext_GetRotY(void)
{
    return &g_EffectContext.rotY;
}

Addr EffectContext_GetEffect(void)
{
    return g_EffectContext.effect;
}
