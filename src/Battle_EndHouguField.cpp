#include "game/battle.h"

extern "C" {

void BattleEffect_RestoreFieldBloom(int);
int BattleEffect_GetFieldSlot(void);
void BattleEffect_SetFieldSlot(int);
void BattleEffect_SetBaseFieldSlot(int);
int Battle_BindFieldTint(void *);
extern void *g_BattleFadeEffect;
extern int D_FFFFFF;

void Battle_EndHouguField(Battle *battle)
{
    int new_var;
    int temp_v0;
    if (battle->freezeFrames == 5) {
        temp_v0 = BattleEffect_GetFieldSlot();
        new_var = 0xF4;
        if (temp_v0 == 1) {
            *((int *)(((signed char *)(*((void **)(((signed char *)battle) + new_var)))) + 0x1144)) = 0;
        } else if (temp_v0 == 2) {
            *((int *)(((signed char *)(*(
                          (void **)(((signed char *)((void *)(((signed char *)battle) + new_var))) + 4)))) +
                      0x1144)) = 0;
            battle->timeFlags = (int)(battle->timeFlags | 0x10);
        }
        BattleEffect_SetFieldSlot(0);
        BattleEffect_SetBaseFieldSlot(0);
        BattleEffect_RestoreFieldBloom(0);
        Battle_BindFieldTint(battle);
        *((int *)(((signed char *)g_BattleFadeEffect) + 4)) = 0;
        *((int *)(((signed char *)g_BattleFadeEffect) + 0)) = 5;
        *((int *)(((signed char *)g_BattleFadeEffect) + 8)) = -1;
        *((int **)(((signed char *)g_BattleFadeEffect) + 0xC)) = &D_FFFFFF;
        *((int *)(((signed char *)g_BattleFadeEffect) + 0x14)) = -1;
    }
}
}
