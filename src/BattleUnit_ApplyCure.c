#include "game/battle_unit.h"

typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
undefined1 BattleUnit_RemoveBuffs(int param_1,int param_2);
bool BattleUnit_CureAilments(int param_1,int param_2);

undefined4 BattleUnit_ApplyCure(BattleUnit *param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int iVar2;

  iVar2 = 0;
  uVar1 = 0;
  switch(param_2) {
  case 6:
    iVar2 = BattleUnit_CureAilments(param_1,0);
    break;
  case 7:
  case 8:
    iVar2 = BattleUnit_CureAilments(param_1,1);
    break;
  case 9:
  case 0x27:
    uVar1 = BattleUnit_RemoveBuffs(param_1,param_3);
    break;
  case 10:
    iVar2 = BattleUnit_CureAilments(param_1,2);
  }
  if (iVar2 != 0) {
    param_1->hitFlags = param_1->hitFlags | 0x2000;
  }
  return uVar1;
}
