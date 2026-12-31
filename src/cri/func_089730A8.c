#include "game/ref.h"
#include "game/addr.h"

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
M2C_UNK criCs_Enter(Addr);
M2C_UNK criCs_Leave(Addr);
extern s32 D_08AF0D54;
s32 func_089730A8(void *arg0, void *arg1)
{
  s32 var_v0;
  void *new_var;
  s8 *new_var2;
  void *var_a0;
  s32 var_s1;
  var_v0 = -1;
  new_var = arg1;
  var_s1 = 0;
  if (arg1 != 0)
  {
    if (arg0 != 0)
    {
      *((s32 *) (((s8 *) new_var) + 0)) = (s32) (*((s32 *) (((s8 *) arg0) + 0x18)));
      criCs_Enter(D_08AF0D54);
      var_a0 = *((REF(void) *) (((s8 *) arg0) + 8));
      var_v0 = var_a0 != 0;
      if (var_v0)
      {
        do
        {
          var_a0 = *((REF(void) *) (((s8 *) var_a0) + 4));
          var_s1 += 1;
        }
        while (var_a0 != 0);
      }
      new_var2 = ((s8 *) arg1) + 4;
      *((s32 *) new_var2) = var_s1;
      criCs_Leave(D_08AF0D54);
      var_v0 = 0;
    }
    else
    {
      *((s32 *) (((s8 *) new_var) + 4)) = 0;
      *((s32 *) (((s8 *) new_var) + 0)) = 0;
    }
  }
  return var_v0;
}
