#include "game/battle.h"
#include "game/layout.h"
#include "game/battle_hud.h"

extern "C" {
typedef struct L {
    char d[0x60];
} L;

extern int g_ResultSe;
extern void *g_Sound;
void MenuIndicator_Release(void *);
void ScrollBar_Release(void *);
void BattleHud_SetHelpText(BattleHud *, int, int);
void Layout_Release(Layout *);
void FileBuf_Release(void *);
void TexBank_Free(int);
void ResTable_Remove(int);
void LayoutRes_Unload(int);
void BattleHud_ReleaseVs(BattleHud *);
void Sound_ReleaseSe(void *, int, int);
void CharaAssets_Free(void);

void BattleMenu_Unload(BattleHud *hud)
{
    int i;
    Battle *b;
    MenuIndicator_Release(((char *)&hud->indicator));
    ScrollBar_Release(hud->scrollBar);
    BattleHud_SetHelpText(hud, 0, 0);
    Layout_Release((Layout *)((L *)&(*(L *)&hud->helpLayout)));
    Layout_Release((Layout *)((L *)&(*(L *)&hud->l420)));
    Layout_Release((Layout *)((L *)&(*(L *)&hud->cmdLayout)));
    Layout_Release((Layout *)((L *)&(*(L *)&hud->supportLayout)));
    for (i = 0; i < 2; i++) {
        Layout_Release((Layout *)(&((L *)hud->damageLayouts)[i]));
        Layout_Release((Layout *)(&((L *)hud->recoveryLayouts)[i]));
    }
    Layout_Release((Layout *)((L *)&(*(L *)&hud->resultLayout)));
    Layout_Release((Layout *)((L *)&(*(L *)&hud->evenLayout)));
    Layout_Release((Layout *)((L *)&(*(L *)&hud->turnLimitLayout)));
    Layout_Release((Layout *)((L *)&(*(L *)&hud->l3C0)));
    FileBuf_Release(hud->text);
    b = Battle_Get();
    if (b && b->turnLimit > 0)
        TexBank_Free(0x1F6);
    TexBank_Free(0x1F5);
    TexBank_Free(0x1F4);
    TexBank_Free(0x1F9);
    ResTable_Remove(0x7D0);
    LayoutRes_Unload(0x7DD);
    LayoutRes_Unload(0x7DC);
    LayoutRes_Unload(0x7D0);
    LayoutRes_Unload(0x7D1);
    LayoutRes_Unload(0x7D2);
    LayoutRes_Unload(0x7D3);
    LayoutRes_Unload(0x7D4);
    LayoutRes_Unload(0x7D5);
    LayoutRes_Unload(0x7D6);
    LayoutRes_Unload(0x7D7);
    LayoutRes_Unload(0x7DB);
    if (b && b->turnLimit > 0)
        LayoutRes_Unload(0x7D8);
    BattleHud_ReleaseVs(hud);
    if (g_ResultSe != -1)
        Sound_ReleaseSe(g_Sound, g_ResultSe, 0);
    CharaAssets_Free();
}
}
