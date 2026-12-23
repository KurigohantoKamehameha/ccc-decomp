extern "C" void* D_08A28468;
extern "C" int BattleEffectLoader_GetFieldId(void*);
extern "C" int BattleEffect_GetFieldId(void){ if (D_08A28468) return BattleEffectLoader_GetFieldId(D_08A28468); return -1; }
