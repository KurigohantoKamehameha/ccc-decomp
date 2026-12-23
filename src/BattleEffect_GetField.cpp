extern "C" int D_08A28468;
extern "C" int BattleEffectLoader_GetField(int, int, int);
extern "C" int BattleEffect_GetField(int p0){ if (D_08A28468 == 0) { return 0; } int r0 = BattleEffectLoader_GetField(D_08A28468, p0, p0); return r0; }
