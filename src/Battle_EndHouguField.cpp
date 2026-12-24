#include "game/battle.h"

extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
void BattleEffect_RestoreFieldBloom(int);
int BattleEffect_GetFieldSlot(void);
void BattleEffect_SetFieldSlot(int);
void BattleEffect_SetBaseFieldSlot(int);
M2C_UNK Battle_BindFieldTint(void *);
extern void *g_BattleFadeEffect;
extern M2C_UNK D_FFFFFF;
void Battle_EndHouguField(Battle *battle)
{
  int new_var;
  s32 temp_v0;
  if (battle->freezeFrames == 5)
  {
    temp_v0 = BattleEffect_GetFieldSlot();
    new_var = 0xF4;
    if (temp_v0 == 1)
    {
      *((s32 *) (((s8 *) (*((void **) (((s8 *) battle) + new_var)))) + 0x1144)) = 0;
    }
    else
      if (temp_v0 == 2)
    {
      *((s32 *) (((s8 *) (*((void **) (((s8 *) ((void *) (((s8 *) battle) + new_var))) + 4)))) + 0x1144)) = 0;
      battle->timeFlags = (s32) (battle->timeFlags | 0x10);
    }
    BattleEffect_SetFieldSlot(0);
    BattleEffect_SetBaseFieldSlot(0);
    BattleEffect_RestoreFieldBloom(0);
    Battle_BindFieldTint(battle);
    *((s32 *) (((s8 *) g_BattleFadeEffect) + 4)) = 0;
    *((s32 *) (((s8 *) g_BattleFadeEffect) + 0)) = 5;
    *((s32 *) (((s8 *) g_BattleFadeEffect) + 8)) = -1;
    *((M2C_UNK **) (((s8 *) g_BattleFadeEffect) + 0xC)) = &D_FFFFFF;
    *((s32 *) (((s8 *) g_BattleFadeEffect) + 0x14)) = -1;
  }
}

}
