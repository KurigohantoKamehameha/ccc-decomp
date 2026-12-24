#include "game/battle_hud.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/layout_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void BattleHud_PlayVs(BattleHud *hud, int vsStep)
{
    int temp_a0;
    int temp_v0;

    temp_v0 = (int)Battle_Get();
    if ((temp_v0 != 0) && ((temp_a0 = (*(int *)((char *)temp_v0 + 0x400)), (temp_a0 == 0)) || (temp_a0 == 4) ||
                              (temp_a0 == 5) || (temp_a0 == 7) || (temp_a0 == 8) || (temp_a0 == 0xA))) {
        hud->vsStep = vsStep;
        if (vsStep != -1) {
            Layout_PlayMotion((Layout *)(void *)((char *)&hud->vsLayout), vsStep, 1, 0);
        }
    }
}

#ifdef __cplusplus
}
#endif
