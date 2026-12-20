#include "game/funcs.h"
extern "C" {

typedef int s32;
void func_0895F960(void *, int);
void func_08961F18(s32 arg0)
{
  int new_var;
  s32 temp_v0;
  new_var = arg0 & 0xFF;
  temp_v0 = BgField_Get();
  if (temp_v0 != 0)
  {
    func_0895F960((void *) temp_v0, new_var);
  }
}

}
