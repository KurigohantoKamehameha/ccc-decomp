#include "game/actor_funcs.h"
#include "game/script.h"
#include "game/script_funcs.h"

extern "C" {
void Actor_SetAiSubState(Actor *actor, int aiSubState)
{
    actor->aiSubState = aiSubState;
    actor->aiFlags = actor->aiFlags & ~1;
    Script_PrepareSub(&actor->script2, ((int *)actor->aiStates)[actor->aiState]);
    Actor_ResetAiDash(actor);
    Actor_ResetAiPause(actor);
    return Actor_RestartAiCycle(actor);
}
}
