struct BattleHud;
extern "C" unsigned char g_BattleHelpVisible;
extern "C" int g_BattleHelpMode;
extern "C" char g_BattleHelpText[];
extern "C" char s_fmt_s_2[];
extern "C" int sprintf(void *, void *, int);

extern "C" void BattleHud_SetHelpText(BattleHud *battleHud, int p1, void *arg2)
{
    if (p1 != 0) {
        g_BattleHelpVisible = 1;
        g_BattleHelpMode = 0;
        sprintf((&g_BattleHelpText), (&s_fmt_s_2), p1);
        return;
    }
    g_BattleHelpVisible = 0;
}
