extern "C" void* D_08A28468;
extern "C" int BattleEffectLoader_GetFieldSlot(void*);
extern "C" int BattleEffect_GetFieldSlot(void){ if (D_08A28468) return BattleEffectLoader_GetFieldSlot(D_08A28468); return -1; }
