#include "game/gfx_light.h"
#include "game/edram_funcs.h"
#include "game/gfx_funcs.h"
#include "game/psp_funcs.h"
#include "game/render_queue_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern char g_GuDisplayList[1];
extern float D_08A29734;
extern float g_FarPlane;
extern char g_ViewMatrix[1];
extern void func_0899E8F4(int, void (*)(void), int);
extern void scePowerSetClockFrequency630(int, int, int);

void Gfx_Init(void)
{
    GfxLight l;
    RenderQueue_Init();
    Gfx_InitMatrixStack();
    sceGuInit();
    sceGuStart(0, g_GuDisplayList, 0x80000);
    sceGuDrawBuffer(1, 0, 0x200);
    sceGuDispBuffer(0x1E0, 0x110, (void *)0x44000, 0x200);
    sceGuDepthBuffer((void *)0x88000, 0x200);
    sceGuOffset(0x710, 0x778);
    sceGuViewport(0x800, 0x800, 0x1E0, 0x110);
    sceGuDepthRange(0xC350, 0x2710);
    sceGuScissor(0, 0, 0x1E0, 0x110);
    sceGuEnable(2);
    sceGuDepthFunc(7);
    sceGuEnable(1);
    Gfx_ResetState();
    l.index = 0;
    l.components = 2;
    l.type = 0;
    l.color = -1;
    l.x = 1.0f;
    l.y = -1.0f;
    l.z = 0.0f;
    Gfx_SetLight(&l);
    l.index = 1;
    Gfx_SetLight(&l);
    l.index = 2;
    Gfx_SetLight(&l);
    l.index = 3;
    Gfx_SetLight(&l);
    Gfx_EnableLight(0xB, 0);
    Gfx_EnableLight(0xC, 0);
    Gfx_EnableLight(0xD, 0);
    Gfx_EnableLight(0xE, 0);
    sceGuEnable(0xA);
    sceGuFog(14.5f, 25.0f, 0xFFFFFF);
    sceGuAmbient((int *)0xFF9B9B9B);
    sceGuAmbientColor(0x808080);
    Vfpu_Mat4Identity(g_ViewMatrix);
    Gfx_SetViewMatrix((const float *)g_ViewMatrix);
    Gfx_SetPerspective(0.7853982f, 480.0f, 272.0f, D_08A29734, g_FarPlane);
    sceGuClearColor(0);
    sceGuClearDepth(0);
    sceGuClearStencil(0);
    Gfx_SetClearValues(0, 0, 0);
    func_0899E8F4(0, Gfx_OnVblank, 0);
    sceGuFinish();
    sceGuSync(0, 0);
    sceGuDisplay(1);
    Edram_Init();
    scePowerSetClockFrequency630(333, 333, 166);
}
}
