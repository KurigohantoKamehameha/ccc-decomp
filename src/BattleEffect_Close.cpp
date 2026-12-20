extern "C" int D_08A28468;
extern "C" int BattleEffect_Dtor(int, int);
extern "C" void BattleEffect_Close(void){ if (D_08A28468 == 0) { return; } BattleEffect_Dtor(D_08A28468, 0x3); D_08A28468 = 0; return; }
