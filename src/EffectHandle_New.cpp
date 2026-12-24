extern "C" int EffectHeap_New(int);
extern "C" int sceVfpuMemset(int, int, int);

extern "C" int EffectHandle_New(void)
{
    int r0 = EffectHeap_New(0x4);
    sceVfpuMemset(r0, 0, 0x4);
    return r0;
}
