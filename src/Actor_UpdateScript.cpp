#include "game/script.h"
#include "game/actor_funcs.h"

extern "C" {
void ScriptContext_SetActor(Actor *);

void Actor_UpdateScript(Actor *actor)
{
    ScriptContext_SetActor(actor);
    int action = Actor_ChooseAction(actor);
    if (action != -1)
        actor->action = action;
    Actor_ApplyAction(actor);
    Script_Update(&actor->script, 1);
}
}
