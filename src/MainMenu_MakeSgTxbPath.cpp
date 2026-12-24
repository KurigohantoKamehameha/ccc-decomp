struct Q { int a; int b; };
extern "C" int SgEntry_GetCharaCode(int); extern "C" char g_MainMenuSgTxbPath[1]; extern "C" char D_089BA0AC[1];
extern "C" void memset(void *, int, int); extern "C" int sprintf(char *, const char *, ...);
extern "C" char *MainMenu_MakeSgTxbPath(Q *q){ int v = SgEntry_GetCharaCode(q->a); if (v) { int b = q->b; if (b >= 0 && b < 4) { memset(g_MainMenuSgTxbPath, 0, 0x80); sprintf(g_MainMenuSgTxbPath, D_089BA0AC, v, b); return g_MainMenuSgTxbPath; } } return 0; }
