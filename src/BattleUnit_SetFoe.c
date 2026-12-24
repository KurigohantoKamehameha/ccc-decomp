#include "game/funcs.h"
#include "game/protos.h"
#include "game/battle_unit.h"
typedef unsigned int undefined4;
void BattleUnit_SetFoe(BattleUnit *param_1, int param_2)
{
  int iVar1;
  undefined4 uVar2;
  unsigned char new_var;
  iVar1 = Battle_Get();
  if (iVar1 != 0)
  {
    if ((param_2 < 0) || (param_2 > 3))
    {
      uVar2 = 0;
    }
    else
    {
      new_var = 0xf4;
      uVar2 = *((undefined4 *) ((iVar1 + new_var) + (param_2 * 4)));
    }
    param_1->foe = uVar2;
  }
  return;
}
