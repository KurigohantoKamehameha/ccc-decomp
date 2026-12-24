extern "C" char D_08AF0C9C[];
extern "C" int sceVfpuMemset(void *, int, int);

extern "C" int EffectTexture_ClearCurrent(int arg0, int arg1, int arg2, int arg3)
{
    int r0 = sceVfpuMemset((&D_08AF0C9C), 0, 0xC);
    return r0;
}
