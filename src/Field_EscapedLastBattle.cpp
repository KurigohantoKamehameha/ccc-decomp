#include "game/funcs.h"
extern "C" {

typedef int s32;
typedef signed char s8;
s32 Field_EscapedLastBattle(void)
{
  s32 temp_v0;
  int new_var;
  temp_v0 = Field_Get();
  if (temp_v0 != 0)
  {
    new_var = temp_v0 + 0x160;
    return (*((s32 *) (((s8 *) new_var) + 0x70))) == 2;
  }
  return 0;
}

}
