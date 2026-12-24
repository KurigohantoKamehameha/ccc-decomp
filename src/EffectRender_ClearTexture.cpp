extern "C" int EffectTexture_ClearCurrent();

extern "C" int EffectRender_ClearTexture(void)
{
    return EffectTexture_ClearCurrent();
}
