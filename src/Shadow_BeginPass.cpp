#include "game/psp_funcs.h"
#include "game/shadow_funcs.h"
#include "game/shadow_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void Shadow_BeginPass(void)
{
    g_ShadowSavedState = (int)sceGuGetAllStatus();
    sceGuDrawBufferList((void *)1, (int *)0xCC000, 0x80);
    sceGuScissor(0, 0, 0x80, 0x40);
    sceGuClearColor(0);
    sceGuDisable(1);
    sceGuDisable(4);
    sceGuDisable(6);
    sceGuDisable(0);
    sceGuDisable(7);
    sceGuAmbient((int *)0xFF9B9B9B);
}

#ifdef __cplusplus
}
#endif
