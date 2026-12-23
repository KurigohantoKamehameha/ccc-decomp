extern "C" void* D_08A28468;
extern "C" void BattleEffectLoader_ReleaseVs(void*);
extern "C" void BattleEffect_ReleaseVs(void){ if (D_08A28468) BattleEffectLoader_ReleaseVs(D_08A28468); }
