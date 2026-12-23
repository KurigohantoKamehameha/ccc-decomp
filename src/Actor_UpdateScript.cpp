#include "game/funcs.h"
#include "game/script.h"
extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
void ScriptContext_SetActor(void *);
int Actor_ChooseAction(void *);
M2C_UNK Actor_ApplyAction(void *, M2C_UNK);
void Actor_UpdateScript(void *arg0)
{
  s32 temp_v0;
  int new_var;
  ScriptContext_SetActor(arg0);
  new_var = Actor_ChooseAction(arg0);
  temp_v0 = new_var;
  if (temp_v0 != (new_var = -1))
  {
    *((s32 *) (((s8 *) arg0) + 0x2C)) = temp_v0;
  }
  Actor_ApplyAction(arg0, new_var);
  Script_Update((Script *)((int)((void *) (((s8 *) arg0) + 0x100))), 1);
}

}
