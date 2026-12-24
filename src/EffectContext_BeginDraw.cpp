extern "C" int EffectContext_SetEffect();
extern "C" int EffectContext_UpdateWorldView();

extern "C" int EffectContext_BeginDraw(void)
{
    EffectContext_SetEffect();
    int r1 = EffectContext_UpdateWorldView();
    return r1;
}
