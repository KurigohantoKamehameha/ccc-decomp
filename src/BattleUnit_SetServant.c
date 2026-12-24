#include "game/funcs.h"
#include "game/protos.h"
#include "game/battle_unit.h"
typedef unsigned int undefined4;
void BattleUnit_SetServant(BattleUnit *param_1, int param_2)
{
  int iVar1;
  int new_var;
  undefined4 uVar2;
  iVar1 = Battle_Get();
  if (iVar1 != 0)
  {
    if ((param_2 < 0) || ((3 + 1) <= param_2))
    {
      uVar2 = 0;
    }
    else
    {
      new_var = iVar1 + 0xf4;
      uVar2 = *((undefined4 *) (new_var + (param_2 * 4)));
    }
    param_1->servant = uVar2;
  }
  return;
}
