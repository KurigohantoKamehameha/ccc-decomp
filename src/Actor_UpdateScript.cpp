#include "game/script.h"
#include "game/actor.h"

extern "C" {
void ScriptContext_SetActor(Actor *);
int Actor_ChooseAction(Actor *);
int Actor_ApplyAction(Actor *);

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
