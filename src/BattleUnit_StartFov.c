typedef unsigned int undefined4;
extern int g_Camera;
int GameCamera_SetFov(void *, float);
void GameCamera_StartFovStep(void *, int, float);
int BattleUnit_CheckCond();
undefined4 BattleUnit_StartFov(float param_1, int param_2, int param_3, int param_4)
{
  int iVar1;
  int new_var;
  new_var = 0;
  if (param_3 < 0)
  {
    return 0;
  }
  iVar1 = BattleUnit_CheckCond(param_2, param_4);
  if (iVar1 != 0)
  {
    if (param_3 == 0)
    {
      GameCamera_SetFov(g_Camera, param_1);
    }
    else
    {
      GameCamera_StartFovStep(g_Camera, param_3, param_1);
    }
  }
  return new_var;
}
