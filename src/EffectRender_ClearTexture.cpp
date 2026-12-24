extern "C" int EffectTexture_ClearCurrent(int, int, int, int);

extern "C" int EffectRender_ClearTexture(int a, int b, int c, int d)
{
    return EffectTexture_ClearCurrent(a, b, c, d);
}
