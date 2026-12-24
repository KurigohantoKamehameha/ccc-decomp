#include "game/battle_effect_paths.h"

typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
int BattleEffectPaths_GetUnit();
int BattleMem_New();
int BattleMem_Free();
int Pak_Open();

void BattleEffectLoader_ReopenPacks(BattleEffectLoader *param_1)

{
  int iVar1;
  int iVar2;

  iVar2 = 0;
  do {
    iVar1 = BattleEffectPaths_GetUnit( (char *)&param_1->paths,iVar2);
    if (iVar1 != 0) {
      Pak_Open(iVar1,0x40000,0xffffffff,BattleMem_New,BattleMem_Free);
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  return;
}
