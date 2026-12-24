#include "game/layout.h"
#include "game/battle_hud.h"
#include "game/battle_hud_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
extern const char s_battle_interface_result_00_txb[1], s_battle_interface_result_all_00_dat[1];
extern int g_ResultPartNames[36], g_ResultParts[36];

void BattleHud_LoadResult(BattleHud *hud)
{
    TexBank_Load((char *)s_battle_interface_result_00_txb, 0x1F5, 0);
    LayoutRes_Load(s_battle_interface_result_all_00_dat, 0x7D4, (void *)1);
    Layout_Setup(&hud->resultLayout, 0x7D4, 0x7D0, 0x1F5, 1, 1);
    int i;
    for (i = 0; i < 36; i++)
        g_ResultParts[i] = Layout_FindPartIndex(&hud->resultLayout, (const char *)g_ResultPartNames[i]);
    Layout_ShowPartNamed(&hud->resultLayout, (const char *)g_ResultPartNames[18], 0);
    Layout_SetPart(&hud->resultLayout, 0, 0x134000B);
    Layout_SetPart(&hud->resultLayout, 0x3C, 0x1340042);
    Layout_SetPart(&hud->resultLayout, 0x3D, 0x1340042);
    Layout_ShowPart(&hud->resultLayout, 0x39, 0);
    Layout_PlayMotion(&hud->resultLayout, 0xE, 1, 0);
    Layout_Update(&hud->resultLayout);
}
}
