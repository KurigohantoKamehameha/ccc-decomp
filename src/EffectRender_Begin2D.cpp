extern "C" int EffectRender_ClearTexture();
extern "C" int EffectRender_SetProjection(int);

extern "C" void EffectRender_Begin2D(void)
{
    EffectRender_ClearTexture();
    EffectRender_SetProjection(0x1);
}
