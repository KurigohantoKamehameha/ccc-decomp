extern "C" int EffectScreen_SetShownTexture(int, int, int);

extern "C" int EffectScreen_UseShownBuffer(void)
{
    int r0 = EffectScreen_SetShownTexture(0x200, 0x200, 0x200);
    return r0;
}
