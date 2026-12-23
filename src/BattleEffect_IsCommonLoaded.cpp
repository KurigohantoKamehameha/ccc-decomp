extern "C" void* D_08A28468;
extern "C" int BattleEffectLoader_IsCommonLoaded(void*);
extern "C" int BattleEffect_IsCommonLoaded(void){ if (D_08A28468) return BattleEffectLoader_IsCommonLoaded(D_08A28468); return 0; }
