#include "game/addr.h"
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
#include "game/gu.h"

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

Addr EffectRender_ResetDepth(void)
{
    Addr result = (Addr)sceVfpuMemset((unsigned char *)&g_EffectLastDepthTest, -1, 0x4);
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

void EffectRender_SetProjection(int onScreen)
{
    if (onScreen == 0) {
        Mat4A proj, view;
        EffectCamera_GetProjection((Mat4 *)&proj);
        sceGuSetMatrix(GU_MATRIX_PROJECTION, &proj);
        sceGuSetMatrix(GU_MATRIX_VIEW, EffectCamera_GetView(&view));
    } else if (onScreen == 1) {
        Mat4A proj;
        float nearPlane = 0.0f, farPlane = 0.0f;
        Mat4A view;
        Vec3W eye, at, up;
        Vfpu_Mat4Identity(&proj);
        EffectCamera_LoadNear(&nearPlane);
        EffectCamera_LoadFar(&farPlane);
        sceVfpuOrthoMatrix(&proj, 0.0f, 480.0f, 0.0f, 272.0f, nearPlane + -500.0f, farPlane + 500.0f);
        sceGuSetMatrix(GU_MATRIX_PROJECTION, &proj);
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
        sceGuSetMatrix(GU_MATRIX_VIEW, &view);
    }
}

void EffectRender_Begin(void)

{
    EffectContext_ClearCounters();
    g_EffectSavedGuState = (Addr)sceGuGetAllStatus();
    sceGuSetStatus(GU_ALPHA_TEST, 1);
    sceGuAlphaFunc(GU_GREATER_EQUAL, 0, 0xff);
    sceGuSetStatus(GU_DEPTH_TEST, 1);
    sceGuSetStatus(GU_SCISSOR_TEST, 1);
    sceGuSetStatus(GU_STENCIL_TEST, 0);
    sceGuSetStatus(GU_BLEND, 1);
    sceGuSetStatus(GU_CULL_FACE, 0);
    sceGuSetStatus(GU_DITHER, 0);
    sceGuSetStatus(GU_FOG, 0);
    sceGuSetStatus(GU_TEXTURE, 0);
    sceGuSetStatus(GU_LIGHTING, 0);
    sceGuSetStatus(GU_LIGHT0, 0);
    sceGuSetStatus(GU_LIGHT1, 0);
    sceGuSetStatus(GU_LIGHT2, 0);
    sceGuSetStatus(GU_LIGHT3, 0);
    sceGuSetStatus(GU_FRAGMENT_2X, 0);
    sceGuDepthMask(1);
    sceGuShadeModel(1);
    sceGuTexOffset(0, 0);
    if ((g_EffectSystem & 0x10) != 0) {
        EffectRender_BeginStub();
    }
}

void EffectRender_End(void)
{
    UAddr view;
    unsigned char proj[64];
    unsigned char viewBuf[64];

    EffectCamera_GetProjection((Mat4 *)((unsigned int *)proj));
    sceGuSetMatrix(GU_MATRIX_PROJECTION, proj);
    view = (UAddr)EffectCamera_GetView((unsigned int *)viewBuf);
    sceGuSetMatrix(GU_MATRIX_VIEW, (const void *)view);
    g_EffectSystem = g_EffectSystem & ~EFFECT_SYSTEM_RENDERING;
    sceGuSetAllStatus((void *)AS_POINTER(g_EffectSavedGuState));
}

void EffectRender_SetDepthTest(Particle *particle, unsigned int depthTest)
{
    if (depthTest != g_EffectLastDepthTest) {
        if (depthTest)
            sceGuDepthFunc(GU_ALWAYS);
        else
            sceGuDepthFunc(GU_GREATER_EQUAL);
        g_EffectLastDepthTest = depthTest;
    }
}
