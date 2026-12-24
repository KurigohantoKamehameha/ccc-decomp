#include "game/funcs.h"
#include "game/protos.h"
#include "game/battle_hud.h"

#ifdef __cplusplus
extern "C" {
#endif
void BattleHud_DrawVs(BattleHud *hud)
{
    if (hud->vsStep != -1) {
        Layout_Draw(((void *)((char *)&hud->vsLayout)));
    }
}

#ifdef __cplusplus
}
#endif
