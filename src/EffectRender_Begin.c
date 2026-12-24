#include "game/effect_globals.h"
#include "game/effect_system_globals.h"

int EffectContext_ClearCounters();
int EffectRender_BeginStub();
int sceGuGetAllStatus();
int sceGuShadeModel();
int sceGuAlphaFunc();
int sceGuDepthMask();
int sceGuSetStatus();
void sceGuTexOffset(float u, float v);

void EffectRender_Begin(void)

{
    EffectContext_ClearCounters();
    g_EffectSavedGuState = sceGuGetAllStatus();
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
