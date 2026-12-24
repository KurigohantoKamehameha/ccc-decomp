#include "game/psp_funcs.h"
#include "game/shadow_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_ShadowSavedState;
extern int D_CC000;
extern int D_FF9B9B9B;

void Shadow_BeginPass(void)
{
    g_ShadowSavedState = (int)sceGuGetAllStatus();
    sceGuDrawBufferList((void *)1, &D_CC000, 0x80);
    sceGuScissor(0, 0, 0x80, 0x40);
    sceGuClearColor(0);
    sceGuDisable(1);
    sceGuDisable(4);
    sceGuDisable(6);
    sceGuDisable(0);
    sceGuDisable(7);
    sceGuAmbient(&D_FF9B9B9B);
}

#ifdef __cplusplus
}
#endif
