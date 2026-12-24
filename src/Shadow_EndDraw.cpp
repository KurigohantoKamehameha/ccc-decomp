#include "game/psp_funcs.h"
#include "game/shadow_funcs.h"

extern "C" int g_ShadowSavedState;

void Shadow_EndDraw(void *arg)
{
    sceGuDepthMask(0);
    sceGuTexMapMode(0, 0, 0);
    sceGuSetAllStatus((void *)g_ShadowSavedState);
}
