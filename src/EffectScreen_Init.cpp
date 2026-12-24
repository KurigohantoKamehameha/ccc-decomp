extern "C" char g_EffectWorkBuffer[];
extern "C" int g_ScreenBreak;
extern "C" int sceVfpuMemset(void *, int, int);
extern "C" int EffectHeap_New(int);

extern "C" int EffectScreen_Init(void)
{
    sceVfpuMemset((&g_EffectWorkBuffer), 0, 0x3A0);
    g_ScreenBreak = 0;
    int r1 = EffectHeap_New(0xBE80);
    g_ScreenBreak = r1;
    return r1;
}
