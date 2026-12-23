extern "C" int D_08A28468;
extern "C" int BattleEffectLoader_SetHouguFieldIds(int, int, int, int);
extern "C" void BattleEffect_SetHouguFieldIds(int p0, int p1){ if (D_08A28468 == 0) { return; } BattleEffectLoader_SetHouguFieldIds(D_08A28468, p0, p1, p1); return; }
