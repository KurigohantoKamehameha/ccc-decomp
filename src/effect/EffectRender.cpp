#include "game/effect_camera_funcs.h"
#include "game/effect_globals.h"
#include "game/effect_render_funcs.h"
#include "game/effect_render_globals.h"
#include "game/effect_system_globals.h"
#include "game/psp_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern int EffectTexture_ClearCurrent();
}

void EffectRender_ResetState(void)
{
    D_08AEFE70 = -1;
    (*(int *)&D_08AEFE74) = -1;
}

void EffectRender_BeginStub(void)
{
}

void EffectRender_ResetTexCount(void)
{
    g_EffectTexCount = 0xFF;
}

void EffectRender_ResetColor(void)
{
    g_EffectColor = -1;
    sceGuColor(0);
}

int EffectRender_ResetDepth(void)
{
    int r0 = (int)sceVfpuMemset((unsigned char *)(&D_08AF08B8), -1, 0x4);
    D_08AF08B0 = 0;
    return r0;
}

void *EffectRender_GetContext(void)
{
    return ((char *)&g_EffectRenderContext);
}

void EffectRender_ClearTexture(void)
{
    EffectTexture_ClearCurrent();
}

void EffectRender_Begin2D(void)
{
    EffectRender_ClearTexture();
    EffectRender_SetProjection(0x1);
}

void EffectRender_Begin3D(void)
{
    EffectRender_ClearTexture();
    EffectRender_SetProjection(0);
}

void EffectRender_SetProjection(int mode)
{
    if (mode == 0) {
        Mat4A m, v;
        EffectCamera_GetProjection((Mat4 *)&m);
        sceGuSetMatrix(0, &m);
        sceGuSetMatrix(1, EffectCamera_GetView(&v));
    } else if (mode == 1) {
        Mat4A p;
        float n = 0.0f, f = 0.0f;
        Mat4A v;
        Vec3W eye, at, up;
        Vfpu_Mat4Identity(&p);
        EffectCamera_LoadNear(&n);
        EffectCamera_LoadFar(&f);
        sceVfpuOrthoMatrix(&p, 0.0f, 480.0f, 0.0f, 272.0f, n + -500.0f, f + 500.0f);
        sceGuSetMatrix(0, &p);
        Vfpu_Mat4Identity(&v);
        eye.x = 0.0f;
        eye.y = 0.0f;
        eye.z = 0.0f;
        eye.w = 0;
        at.x = 0.0f;
        at.y = 0.0f;
        at.z = 1.0f;
        at.w = 0;
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        up.w = 0;
        Vfpu_Mat4LookAt(&v, &at, &eye, &up);
        sceGuSetMatrix(1, &v);
    }
}

int EffectContext_ClearCounters();

void EffectRender_Begin(void)

{
    EffectContext_ClearCounters();
    g_EffectSavedGuState = (int)sceGuGetAllStatus();
    sceGuSetStatus(0, 1);
    sceGuAlphaFunc(7, 0, 0xff);
    sceGuSetStatus(1, 1);
    sceGuSetStatus(2, 1);
    sceGuSetStatus(3, 0);
    sceGuSetStatus(4, 1);
    sceGuSetStatus(5, 0);
    sceGuSetStatus(6, 0);
    sceGuSetStatus(7, 0);
    sceGuSetStatus(9, 0);
    sceGuSetStatus(10, 0);
    sceGuSetStatus(0xb, 0);
    sceGuSetStatus(0xc, 0);
    sceGuSetStatus(0xd, 0);
    sceGuSetStatus(0xe, 0);
    sceGuSetStatus(0x15, 0);
    sceGuDepthMask(1);
    sceGuShadeModel(1);
    sceGuTexOffset(0, 0);
    if ((g_EffectSystem & 0x10) != 0) {
        EffectRender_BeginStub();
    }
    return;
}

void EffectRender_End(void)
{
    unsigned int uVar1;
    unsigned char auStack_90[64];
    unsigned char auStack_50[64];

    EffectCamera_GetProjection((Mat4 *)((unsigned int *)auStack_90));
    sceGuSetMatrix(0, auStack_90);
    uVar1 = (unsigned int)EffectCamera_GetView((unsigned int *)auStack_50);
    sceGuSetMatrix(1, (const void *)uVar1);
    g_EffectSystem = g_EffectSystem & 0xfffffffd;
    sceGuSetAllStatus((void *)g_EffectSavedGuState);
    return;
}
