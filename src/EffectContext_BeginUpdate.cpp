struct Effect;
extern "C" int EffectContext_SetEffect();
extern "C" int EffectContext_UpdateInverse();
extern "C" int EffectContext_BeginUpdateStub();

extern "C" void EffectContext_BeginUpdate(Effect *effect)
{
    EffectContext_SetEffect();
    EffectContext_UpdateInverse();
    EffectContext_BeginUpdateStub();
}
