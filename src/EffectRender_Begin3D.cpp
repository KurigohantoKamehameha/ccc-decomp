extern "C" int EffectRender_ClearTexture();
extern "C" int EffectRender_SetProjection(int);

extern "C" int EffectRender_Begin3D(void)
{
    EffectRender_ClearTexture();
    int r1 = EffectRender_SetProjection(0);
    return r1;
}
