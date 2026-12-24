extern "C" char D_08AF08B8[];
extern "C" int D_08AF08B0;
extern "C" int sceVfpuMemset(void *, int, int);

extern "C" int EffectRender_ResetDepth(void)
{
    int r0 = sceVfpuMemset((&D_08AF08B8), -1, 0x4);
    D_08AF08B0 = 0;
    return r0;
}
