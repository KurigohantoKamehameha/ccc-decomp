struct Q { int a; int b; };
extern "C" int SgEntry_GetCharaCode(int); extern "C" char g_MainMenuSgPakName[1]; extern "C" char D_089BA090[1];
extern "C" void memset(void *, int, int); extern "C" int sprintf(char *, const char *, ...);
extern "C" char *MainMenu_MakeSgPakName(Q *q){ int v = SgEntry_GetCharaCode(q->a); if (v) { int b = q->b; if (b >= 0 && b < 4) { memset(g_MainMenuSgPakName, 0, 0x80); sprintf(g_MainMenuSgPakName, D_089BA090, v, b); return g_MainMenuSgPakName; } } return 0; }
