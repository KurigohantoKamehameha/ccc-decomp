extern "C" void* D_08A28468;
extern "C" int BattleEffectLoader_IsUnitPacksLoaded(void*);
extern "C" int BattleEffect_IsUnitPacksLoaded(void){ if (D_08A28468) return BattleEffectLoader_IsUnitPacksLoaded(D_08A28468); return 0; }
