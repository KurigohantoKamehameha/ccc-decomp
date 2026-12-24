#include "game/battle_hud_funcs.h"
#include "game/libc_funcs.h"

extern "C" unsigned char g_BattleHelpVisible;
extern "C" int g_BattleHelpMode;
extern "C" char g_BattleHelpText[];
extern "C" char s_fmt_s_2[];

void BattleHud_SetHelpText(BattleHud *battleHud, int p1, void *arg2)
{
    if (p1 != 0) {
        g_BattleHelpVisible = 1;
        g_BattleHelpMode = 0;
        sprintf((char *)(&g_BattleHelpText), (const char *)(&s_fmt_s_2), p1);
        return;
    }
    g_BattleHelpVisible = 0;
}
