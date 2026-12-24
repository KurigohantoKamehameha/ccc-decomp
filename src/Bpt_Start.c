#include "game/funcs.h"
#include "game/bpt.h"

int Task_SetEnabled();

void Bpt_Start(Bpt *bpt,unsigned int src,unsigned int param_3)
{
  unsigned int uVar1;

  bpt->f5C = src;
  bpt->f48 = 0;
  bpt->f50 = 0;
  bpt->f54 = 0;
  bpt->f58 = param_3;
  uVar1 = Text_Parse(src,0xffffffff,0xffffffff,0xffffffff,0xffffffff,0,0,0,0,0,10);
  bpt->f4C = uVar1;
  Task_SetEnabled(bpt,1);
  return;
}
