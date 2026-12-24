#include "game/layout.h"
#include "game/battle_hud.h"

extern "C" {
extern const char s_battle_interface_result_00_txb[1], s_battle_interface_result_all_00_dat[1];
extern int g_ResultPartNames[36], g_ResultParts[36];
extern void TexBank_Load(const char *, int, int);
extern void LayoutRes_Load(const char *, int, int);
extern void Layout_Setup(Layout *, int, int, int, int, int);
extern int Layout_FindPartIndex(Layout *, int);
extern void Layout_ShowPartNamed(Layout *, int, unsigned char);
extern void Layout_SetPart(Layout *, int, int);
extern void Layout_ShowPart(Layout *, int, int);
extern void Layout_PlayMotion(Layout *, int, int, int);
extern void Layout_Update(Layout *);

void BattleHud_LoadResult(BattleHud *hud)
{
    TexBank_Load(s_battle_interface_result_00_txb, 0x1F5, 0);
    LayoutRes_Load(s_battle_interface_result_all_00_dat, 0x7D4, 1);
    Layout_Setup(&hud->resultLayout, 0x7D4, 0x7D0, 0x1F5, 1, 1);
    int i;
    for (i = 0; i < 36; i++)
        g_ResultParts[i] = Layout_FindPartIndex(&hud->resultLayout, g_ResultPartNames[i]);
    Layout_ShowPartNamed(&hud->resultLayout, g_ResultPartNames[18], 0);
    Layout_SetPart(&hud->resultLayout, 0, 0x134000B);
    Layout_SetPart(&hud->resultLayout, 0x3C, 0x1340042);
    Layout_SetPart(&hud->resultLayout, 0x3D, 0x1340042);
    Layout_ShowPart(&hud->resultLayout, 0x39, 0);
    Layout_PlayMotion(&hud->resultLayout, 0xE, 1, 0);
    Layout_Update(&hud->resultLayout);
}
}
