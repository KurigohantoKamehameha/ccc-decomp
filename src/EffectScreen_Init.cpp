#include "game/effect_heap_funcs.h"
#include "game/effect_screen_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" char g_EffectWorkBuffer[];
extern "C" int g_ScreenBreak;

int EffectScreen_Init(void)
{
    sceVfpuMemset((unsigned char *)(&g_EffectWorkBuffer), 0, 0x3A0);
    g_ScreenBreak = 0;
    int r1 = (int)EffectHeap_New(0xBE80);
    g_ScreenBreak = r1;
    return r1;
}
