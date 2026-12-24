#include "game/effect_screen_funcs.h"
#include "game/frame_globals.h"

extern "C" char *sceGeEdramGetAddr(void);

char *EffectScreen_GetDrawBuffer(void)
{
    char *p = sceGeEdramGetAddr();
    if (!(g_FrameIndex & 1))
        p += 0x44000;
    return p;
}
