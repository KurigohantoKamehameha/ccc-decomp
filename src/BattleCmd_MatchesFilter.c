typedef unsigned int undefined4;
typedef unsigned char bool;
bool BattleCmd_IsSkill(int param_1);
bool BattleCmd_IsHougu(int param_1);
undefined4 BattleCmd_MatchesFilter(int param_1, int param_2)
{
  int iVar1;
  undefined4 uVar2;
  uVar2 = 0;
  if ((param_1 == 0) || (param_1 == 5))
  {
    uVar2 = 1;
  }
  else
    if ((param_1 == 1) && (param_2 == 2))
  {
    uVar2 = 1;
  }
  else
    if ((param_1 == 2) && (param_2 == 1))
  {
    param_1 = param_1;
    uVar2 = 1;
  }
  else
    if ((param_1 == 3) && (param_2 == 3))
  {
    uVar2 = 1;
  }
  else
    if ((param_1 == 4) && ((iVar1 = BattleCmd_IsSkill(param_2), iVar1 != 0)))
  {
    uVar2 = 1;
  }
  else
    if ((param_1 == 6) && ((iVar1, (BattleCmd_IsSkill(param_2) != 0) && ((iVar1 = BattleCmd_IsHougu(param_2), iVar1 == 0)))))
  {
    uVar2 = 1;
  }
  return uVar2;
}
