#include "game/ref.h"
#include "game/addr.h"

typedef int s32;
typedef signed char s8;
void func_0896ED08(void *);
extern REF(void) D_08AF0D30;
void func_0896F2B0(Addr arg0)
{
  void *temp_a0;
  s8 *new_var;
  void *temp_a1;
  void *temp_v1;
  s8 *new_var2;
  void *var_s0;
  void *var_s2;
  var_s2 = 0;
  var_s0 = *(*((REF(REF(void)) *) (((s8 *) D_08AF0D30) - -0x3C)));
  if (var_s0 != 0)
  {
    do
    {
      temp_v1 = var_s0;
      new_var2 = (new_var = (s8 *) var_s0);
      temp_a0 = var_s0;
      var_s0 = *((REF(void) *) (((s8 *) var_s0) + 4));
      if ((*((s32 *) (new_var2 + 0x30))) != arg0)
      {
        if (var_s2 == 0)
        {
          var_s2 = temp_v1;
        }
      }
      else
      {
        temp_a1 = *((REF(void) *) (((s8 *) temp_v1) + 0));
        if (temp_a1 != 0)
        {
          *((REF(REF(void)) *) (((s8 *) temp_a1) + 4)) = (REF(void) *) (*((REF(REF(void)) *) (((s8 *) temp_v1) + 4)));
        }
        if ((*((REF(REF(void)) *) (((s8 *) temp_v1) + 4))) != 0)
        {
          *(*((REF(REF(void)) *) (((s8 *) temp_v1) + 4))) = temp_a1;
        }
        func_0896ED08(temp_a0);
      }
    }
    while (var_s0 != 0);
  }
  *(*((REF(REF(void)) *) (((s8 *) D_08AF0D30) + 0x3C))) = var_s2;
}
