#include "game/effect_camera_funcs.h"
#include "game/effect_render_funcs.h"
#include "game/psp_funcs.h"
#include "game/effect_globals.h"
#include "game/effect_system_globals.h"

extern "C" {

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
}
