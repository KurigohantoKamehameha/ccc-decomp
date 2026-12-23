struct Q { int a; int b; };
extern "C" int SgEntry_GetCharaCode(int); extern "C" char D_08A2E120[1]; extern "C" char D_089BA090[1];
extern "C" void memset(void *, int, int); extern "C" int sprintf(char *, const char *, ...);
extern "C" char *MainMenu_MakeSgPakName(Q *q){ int v = SgEntry_GetCharaCode(q->a); if (v) { int b = q->b; if (b >= 0 && b < 4) { memset(D_08A2E120, 0, 0x80); sprintf(D_08A2E120, D_089BA090, v, b); return D_08A2E120; } } return 0; }
