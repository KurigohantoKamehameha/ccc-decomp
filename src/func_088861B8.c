#include "game/funcs.h"
#include "game/protos.h"
typedef unsigned int undefined4;
int func_088866F4();
undefined4 func_088861B8(undefined4 param_1, undefined4 *param_2)
{
  int iVar1;
  undefined4 auStack_40[6];
  undefined4 auStack_28[5];
  undefined4 local_14;
  undefined4 *new_var;
  iVar1 = InfoMatPop_IdToIndex(param_1);
  new_var = &local_14;
  if ((iVar1 < 0) || ((iVar1 = func_088866F4(iVar1, auStack_40, auStack_28), iVar1 == 0)))
  {
    return 0;
  }
  *param_2 = *(&local_14);
  return 1;
}
