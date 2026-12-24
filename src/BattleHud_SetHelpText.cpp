extern "C" unsigned char g_BattleHelpVisible;
extern "C" int g_BattleHelpMode;
extern "C" char g_BattleHelpText[];
extern "C" char D_089B16C0[];
extern "C" int sprintf(void*, void*, int);
extern "C" void BattleHud_SetHelpText(int p0, int p1){ if (!(p1 == 0)) { g_BattleHelpVisible = 0x1; g_BattleHelpMode = 0; sprintf((&g_BattleHelpText), (&D_089B16C0), p1); return; } g_BattleHelpVisible = 0; return; }
