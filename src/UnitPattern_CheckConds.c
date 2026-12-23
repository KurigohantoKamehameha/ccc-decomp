typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
uint BattleUnit_CheckPatternCond(undefined4 *param_1,uint param_2,uint param_3);

undefined4
UnitPattern_CheckConds(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4,int param_5,
             undefined4 param_6,undefined4 param_7,undefined4 param_8,undefined4 uStackX_0)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;

  iVar1 = BattleUnit_CheckPatternCond(param_1,param_2,param_7);
  iVar2 = BattleUnit_CheckPatternCond(param_1,param_4,param_8);
  iVar3 = BattleUnit_CheckPatternCond(param_1,param_6,uStackX_0);
  uVar4 = 0;
  if (param_3 == 0) {
    if (iVar1 != 0 || iVar2 != 0) {
      if (param_5 == 0) {
        uVar4 = 1;
      }
      else if ((param_5 == 1) && (iVar3 != 0)) {
        uVar4 = 1;
      }
    }
  }
  else if (((param_3 == 1) && (iVar1 != 0)) && (iVar2 != 0)) {
    if (param_5 == 0) {
      uVar4 = 1;
    }
    else if ((param_5 == 1) && (iVar3 != 0)) {
      uVar4 = 1;
    }
  }
  return uVar4;
}
