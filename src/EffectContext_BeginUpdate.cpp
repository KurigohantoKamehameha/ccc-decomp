extern "C" int EffectContext_SetEffect();
extern "C" int EffectContext_UpdateInverse();
extern "C" int EffectContext_BeginUpdateStub();

extern "C" int EffectContext_BeginUpdate(void)
{
    EffectContext_SetEffect();
    EffectContext_UpdateInverse();
    int r2 = EffectContext_BeginUpdateStub();
    return r2;
}
