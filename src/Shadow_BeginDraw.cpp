#include "game/psp_funcs.h"
#include "game/shadow_funcs.h"
#include "game/shadow_globals.h"

extern "C" {

void Shadow_BeginDraw(void *arg)
{
    g_ShadowSavedState = (int)sceGuGetAllStatus();
    sceGuEnable(1);
    sceGuTexFilter(1, 1);
    sceGuShadeModel(0);
    sceGuTexWrap(1, 1);
    sceGuEnable(0);
    sceGuEnable(4);
    sceGuDisable(5);
    sceGuDisable(6);
    sceGuDisable(7);
    sceGuDepthMask(1);
    sceGuBlendFunc(2, 2, 10, 0, 0xffffffff);
    sceGuTexFunc(0, 0);
    sceGuTexMode(1, 0, 0, 0);
    sceGuTexMapMode(1, 0, 0);
    sceGuTexProjMapMode(0);
    sceGuAmbient((int *)0xff9b9b9b);
    return;
}
}
