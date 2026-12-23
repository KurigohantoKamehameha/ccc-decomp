extern "C" void* D_08A28468;
extern "C" int BattleEffectLoader_GetBaseFieldSlot(void*);
extern "C" int BattleEffect_GetBaseFieldSlot(void){ if (D_08A28468) return BattleEffectLoader_GetBaseFieldSlot(D_08A28468); return -1; }
