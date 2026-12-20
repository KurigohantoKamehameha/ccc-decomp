#include "game/funcs.h"
extern "C" {

typedef int s32;
void func_0895F64C(void *, int, int, int);
void func_08961DAC(s32 arg0, s32 arg1, s32 arg2)
{
  int new_var;
  s32 temp_v0;
  new_var = arg2 & 0xFF;
  temp_v0 = BgField_Get();
  if (temp_v0 != 0)
  {
    func_0895F64C((void *) temp_v0, arg0, arg1, new_var);
  }
}

}
