extern "C" int D_08A28468;
extern "C" int BattleEffectLoader_RequestField(int, int, int);
extern "C" void BattleEffect_RequestField(int p0){ if (D_08A28468 == 0) { return; } BattleEffectLoader_RequestField(D_08A28468, p0, p0); return; }
