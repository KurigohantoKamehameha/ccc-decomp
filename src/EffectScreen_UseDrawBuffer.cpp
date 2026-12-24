extern "C" int EffectScreen_SetDrawTexture(int, int, int);

extern "C" int EffectScreen_UseDrawBuffer(void)
{
    int r0 = EffectScreen_SetDrawTexture(0x200, 0x200, 0x200);
    return r0;
}
