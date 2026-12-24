#include "game/layout.h"
#include "game/battle_hud.h"

#ifdef __cplusplus
extern "C" {
#endif
void Layout_Update(void *);

void BattleHud_UpdateVs(BattleHud *hud)
{
    if (hud->vsStep != -1) {
        Layout_Update(((void *)((char *)&hud->vsLayout)));
    }
}

#ifdef __cplusplus
}
#endif
