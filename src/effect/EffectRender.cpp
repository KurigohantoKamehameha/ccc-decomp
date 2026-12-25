#include "game/effect_camera_funcs.h"
#include "game/effect_context_funcs.h"
#include "game/effect_globals.h"
#include "game/effect_render_funcs.h"
#include "game/effect_render_globals.h"
#include "game/effect_system_globals.h"
#include "game/effect_texture_funcs.h"
#include "game/psp_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

void EffectRender_ResetState(void)
{
    g_EffectLastKind = -1;
    (*(int *)&g_EffectLastBlend) = -1;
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
    int result = (int)sceVfpuMemset((unsigned char *)&g_EffectLastDepthTest, -1, 0x4);
    D_08AF08B0 = 0;
    return result;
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
        Mat4A proj, view;
        EffectCamera_GetProjection((Mat4 *)&proj);
        sceGuSetMatrix(0, &proj);
        sceGuSetMatrix(1, EffectCamera_GetView(&view));
    } else if (mode == 1) {
        Mat4A proj;
        float nearPlane = 0.0f, farPlane = 0.0f;
        Mat4A view;
        Vec3W eye, at, up;
        Vfpu_Mat4Identity(&proj);
        EffectCamera_LoadNear(&nearPlane);
        EffectCamera_LoadFar(&farPlane);
        sceVfpuOrthoMatrix(&proj, 0.0f, 480.0f, 0.0f, 272.0f, nearPlane + -500.0f, farPlane + 500.0f);
        sceGuSetMatrix(0, &proj);
        Vfpu_Mat4Identity(&view);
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
        Vfpu_Mat4LookAt(&view, &at, &eye, &up);
        sceGuSetMatrix(1, &view);
    }
}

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
}

void EffectRender_End(void)
{
    unsigned int view;
    unsigned char proj[64];
    unsigned char viewBuf[64];

    EffectCamera_GetProjection((Mat4 *)((unsigned int *)proj));
    sceGuSetMatrix(0, proj);
    view = (unsigned int)EffectCamera_GetView((unsigned int *)viewBuf);
    sceGuSetMatrix(1, (const void *)view);
    g_EffectSystem = g_EffectSystem & 0xfffffffd;
    sceGuSetAllStatus((void *)g_EffectSavedGuState);
}

void EffectRender_SetDepthTest(Particle *particle, unsigned int depthTest)
{
    if (depthTest != g_EffectLastDepthTest) {
        if (depthTest)
            sceGuDepthFunc(1);
        else
            sceGuDepthFunc(7);
        g_EffectLastDepthTest = depthTest;
    }
}
