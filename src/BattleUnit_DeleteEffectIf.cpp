extern "C" int BattleUnit_CheckCond(int, int);
extern "C" int BattleUnit_DeleteEffectById(int, int);
extern "C" int BattleUnit_DeleteEffectIf(int p0, int p1, int p2){ int r0 = BattleUnit_CheckCond(p0, p2); if (r0 == 0) { return r0; } BattleUnit_DeleteEffectById(p0, p1); return r0; }
