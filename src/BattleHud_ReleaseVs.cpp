#include "game/funcs.h"
#include "game/protos.h"
#include "game/battle_hud.h"
#include "game/battle_hud_funcs.h"
extern "C" int BattleEffect_ReleaseVs();

int BattleHud_ReleaseVs(BattleHud *hud)
{
    Layout_Release(((char *)&hud->vsLayout));
    TexBank_Free(0x1F8);
    ResTable_Remove(0x7D2);
    LayoutRes_Unload(0x7DA);
    int result = BattleEffect_ReleaseVs();
    hud->vsStep = -1;
    return result;
}
