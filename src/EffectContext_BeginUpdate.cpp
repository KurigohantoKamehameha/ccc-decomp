extern "C" int EffectContext_SetEffect();
extern "C" int EffectContext_UpdateInverse();
extern "C" int func_08943AE4();
extern "C" int EffectContext_BeginUpdate(void){ EffectContext_SetEffect(); EffectContext_UpdateInverse(); int r2 = func_08943AE4(); return r2; }
