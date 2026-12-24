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
void Battle_EndHouguField(void *arg0)
{
  int new_var;
  s32 temp_v0;
  if ((*((s32 *) (((s8 *) arg0) + 0x34C))) == 5)
  {
    temp_v0 = BattleEffect_GetFieldSlot();
    new_var = 0xF4;
    if (temp_v0 == 1)
    {
      *((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + new_var)))) + 0x1144)) = 0;
    }
    else
      if (temp_v0 == 2)
    {
      *((s32 *) (((s8 *) (*((void **) (((s8 *) ((void *) (((s8 *) arg0) + new_var))) + 4)))) + 0x1144)) = 0;
      *((s32 *) (((s8 *) arg0) + 0x348)) = (s32) ((*((s32 *) (((s8 *) arg0) + 0x348))) | 0x10);
    }
    BattleEffect_SetFieldSlot(0);
    BattleEffect_SetBaseFieldSlot(0);
    BattleEffect_RestoreFieldBloom(0);
    Battle_BindFieldTint(arg0);
    *((s32 *) (((s8 *) g_BattleFadeEffect) + 4)) = 0;
    *((s32 *) (((s8 *) g_BattleFadeEffect) + 0)) = 5;
    *((s32 *) (((s8 *) g_BattleFadeEffect) + 8)) = -1;
    *((M2C_UNK **) (((s8 *) g_BattleFadeEffect) + 0xC)) = &D_FFFFFF;
    *((s32 *) (((s8 *) g_BattleFadeEffect) + 0x14)) = -1;
  }
}

}
