extern "C" int D_08A28468;
extern "C" int BattleEffectLoader_SetBaseFieldSlot(int, int, int);
extern "C" void BattleEffect_SetBaseFieldSlot(int p0){ if (D_08A28468 == 0) { return; } BattleEffectLoader_SetBaseFieldSlot(D_08A28468, p0, p0); return; }
