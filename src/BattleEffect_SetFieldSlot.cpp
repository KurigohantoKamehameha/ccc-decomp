extern "C" int D_08A28468;
extern "C" int BattleEffectLoader_SetFieldSlot(int, int, int);
extern "C" void BattleEffect_SetFieldSlot(int p0){ if (D_08A28468 == 0) { return; } BattleEffectLoader_SetFieldSlot(D_08A28468, p0, p0); return; }
