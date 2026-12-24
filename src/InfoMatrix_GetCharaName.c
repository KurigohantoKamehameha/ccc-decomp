#include "game/funcs.h"
#include "game/info_matrix.h"
typedef unsigned int undefined4;
typedef unsigned int uint;
undefined4 InfoMatPop_GetFlagTables(undefined4 param_1, undefined4 *param_2, undefined4 *param_3);
undefined4 InfoMatrix_GetCharaName(InfoMatrix *param_1, int param_2)
{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int local_50[12];
  local_50[0] = -1;
  local_50[1] = 0xffffffff;
  local_50[2] = 0xffffffff;
  local_50[3] = 0xffffffff;
  local_50[4] = 0xffffffff;
  local_50[5] = 0xffffffff;
  local_50[6] = 0xffffffff;
  local_50[7] = 0xffffffff;
  local_50[8] = 0xffffffff;
  local_50[9] = 0xffffffff;
  local_50[10] = 0xffffffff;
  local_50[0xb] = 0xffffffff;
  uVar3 = 0;
  iVar1 = InfoMatPop_GetFlagTables(param_2, local_50, local_50 + 6);
  if (iVar1 != 0)
  {
    iVar2 = local_50[0] + (-1);
    iVar1 = Flag_Get(local_50[0]);
    if (!(iVar1 == 0))
    {
      uVar3 = Chunk_Find( (char *)&param_1->text, (param_2 * 2) + 1);
    }
    else
    {
      iVar1 = Flag_Get(iVar2);
      if (iVar1 != 0)
      {
        uVar3 = Chunk_Find( (char *)&param_1->text, param_2 * 2);
      }
    }
  }
  return uVar3;
}
