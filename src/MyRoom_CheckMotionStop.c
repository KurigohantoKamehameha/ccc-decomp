#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
typedef int s32;
int func_088B8838(Layout *, int);
extern s32 D_08A29338;
void MyRoom_CheckMotionStop(s32 arg0)
{
  Layout *temp_s1;
  temp_s1 = arg0 + 0xB0;
  if (func_088B8838(temp_s1, D_08A29338) != 0)
  {
 do { Layout_IsMotionStop(arg0 + 0x50); } while (0);
    return;
  }
  Layout_IsMotionStop(temp_s1);
}
