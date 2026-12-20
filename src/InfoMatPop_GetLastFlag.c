#include "game/funcs.h"
#include "game/protos.h"
typedef unsigned int undefined4;
int InfoMatPop_GetFlagTables();
undefined4 InfoMatPop_GetLastFlag(undefined4 param_1, undefined4 *param_2)
{
  int iVar1;
  undefined4 auStack_40[6];
  undefined4 auStack_28[5];
  undefined4 local_14;
  undefined4 *new_var;
  iVar1 = InfoMatPop_IdToIndex(param_1);
  new_var = &local_14;
  if ((iVar1 < 0) || ((iVar1 = InfoMatPop_GetFlagTables(iVar1, auStack_40, auStack_28), iVar1 == 0)))
  {
    return 0;
  }
  *param_2 = *(&local_14);
  return 1;
}
