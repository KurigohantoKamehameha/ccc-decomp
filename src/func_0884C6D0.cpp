#include "game/funcs.h"
#include "game/protos.h"
extern "C" {

typedef int s32;
typedef signed char s8;
s32 func_0884C6D0(void)
{
  s32 *new_var;
  s32 temp_v0;
  temp_v0 = Battle_Get();
  if (temp_v0 != 0)
  {
    new_var = (s32 *) (((s8 *) temp_v0) + 0xF4);
    return *new_var;
  }
  return 0;
}

}
