#include "game/effect_heap_funcs.h"
#include "game/effect_screen_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/effect_globals.h"
#include "game/screen_break_globals.h"

int EffectScreen_Init(void)
{
    sceVfpuMemset((unsigned char *)(&g_EffectWorkBuffer), 0, 0x3A0);
    (*(int *)&g_ScreenBreak) = 0;
    int r1 = (int)EffectHeap_New(0xBE80);
    (*(int *)&g_ScreenBreak) = r1;
    return r1;
}
