extern "C" void* D_08A28468;
extern "C" int BattleEffectLoader_IsVsLoaded(void*);
extern "C" int BattleEffect_IsVsLoaded(void){ if (D_08A28468) return BattleEffectLoader_IsVsLoaded(D_08A28468); return 0; }
