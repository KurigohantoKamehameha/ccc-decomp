extern "C" unsigned char D_08A2868C;
extern "C" int D_08A28690;
extern "C" char D_08A2D734[];
extern "C" char D_089B16C0[];
extern "C" int sprintf(void*, void*, int);
extern "C" void BattleHud_SetHelpText(int p0, int p1){ if (!(p1 == 0)) { D_08A2868C = 0x1; D_08A28690 = 0; sprintf((&D_08A2D734), (&D_089B16C0), p1); return; } D_08A2868C = 0; return; }
