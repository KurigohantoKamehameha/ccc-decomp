struct Effect;
extern "C" int EffectContext_SetEffect();
extern "C" int EffectContext_UpdateWorldView();

extern "C" void EffectContext_BeginDraw(Effect *effect)
{
    EffectContext_SetEffect();
    EffectContext_UpdateWorldView();
}
