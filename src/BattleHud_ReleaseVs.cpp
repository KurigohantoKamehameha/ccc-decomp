#include "game/battle_hud.h"
#include "game/battle_hud_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
extern "C" int BattleEffect_ReleaseVs();

int BattleHud_ReleaseVs(BattleHud *hud)
{
    Layout_Release(&hud->vsLayout);
    TexBank_Free(0x1F8);
    ResTable_Remove(0x7D2);
    LayoutRes_Unload(0x7DA);
    int result = BattleEffect_ReleaseVs();
    hud->vsStep = -1;
    return result;
}
