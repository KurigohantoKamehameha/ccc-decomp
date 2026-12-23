#include "game/funcs.h"
extern "C" {

typedef int s32;
void func_08805B58(int);
void Field_ResetSceneFlags(void)
{
  s32 var_a0;
  s32 var_s0;
  func_08805B58(-1);
  var_s0 = 0x707;
  var_a0 = 0x707;
  do
  {
    var_a0 = var_s0;
    Flag_Set(var_a0, 0);
    var_s0 += 1;
  }
  while (var_s0 < 0x747);
}

}
