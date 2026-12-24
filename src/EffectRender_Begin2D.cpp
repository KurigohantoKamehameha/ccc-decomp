extern "C" int EffectRender_ClearTexture();
extern "C" int EffectRender_SetProjection(int);

extern "C" int EffectRender_Begin2D(void)
{
    EffectRender_ClearTexture();
    int r1 = EffectRender_SetProjection(0x1);
    return r1;
}
