#include "game/script.h"
#include "game/actor.h"
extern "C" {

void ScriptContext_SetActor(void *);
int Actor_ChooseAction(void *);
int Actor_ApplyAction(void *, int);
void Actor_UpdateScript(Actor *actor)
{
  int temp_v0;
  int new_var;
  ScriptContext_SetActor(actor);
  new_var = Actor_ChooseAction(actor);
  temp_v0 = new_var;
  if (temp_v0 != (new_var = -1))
  {
    actor->action = temp_v0;
  }
  Actor_ApplyAction(actor, new_var);
  Script_Update((Script *)((int)((void *) ((char *)&actor->script))), 1);
}

}
