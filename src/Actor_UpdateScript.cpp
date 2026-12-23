#include "game/funcs.h"
#include "game/script.h"
extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
void func_08807764(void *);
int func_0881AF08(void *);
M2C_UNK func_0881ADB8(void *, M2C_UNK);
void Actor_UpdateScript(void *arg0)
{
  s32 temp_v0;
  int new_var;
  func_08807764(arg0);
  new_var = func_0881AF08(arg0);
  temp_v0 = new_var;
  if (temp_v0 != (new_var = -1))
  {
    *((s32 *) (((s8 *) arg0) + 0x2C)) = temp_v0;
  }
  func_0881ADB8(arg0, new_var);
  Script_Update((Script *)((int)((void *) (((s8 *) arg0) + 0x100))), 1);
}

}
