#include "game/script.h"
#include "game/actor.h"
extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
void ScriptContext_SetActor(void *);
int Actor_ChooseAction(void *);
M2C_UNK Actor_ApplyAction(void *, M2C_UNK);
void Actor_UpdateScript(Actor *arg0)
{
  s32 temp_v0;
  int new_var;
  ScriptContext_SetActor(arg0);
  new_var = Actor_ChooseAction(arg0);
  temp_v0 = new_var;
  if (temp_v0 != (new_var = -1))
  {
    arg0->action = temp_v0;
  }
  Actor_ApplyAction(arg0, new_var);
  Script_Update((Script *)((int)((void *) ((char *)&arg0->script))), 1);
}

}
