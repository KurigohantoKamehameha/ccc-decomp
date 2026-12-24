#include "game/layout.h"
#include "game/battle_hud.h"
#include "game/battle_hud_funcs.h"
#include "game/layout_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void BattleHud_UpdateVs(BattleHud *hud)
{
    if (hud->vsStep != -1) {
        Layout_Update((Layout *)(void *)((char *)&hud->vsLayout));
    }
}

#ifdef __cplusplus
}
#endif
