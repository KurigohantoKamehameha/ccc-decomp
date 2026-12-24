#include "game/actor_funcs.h"
#include "game/script.h"
#include "game/script_funcs.h"

extern "C" {
void Actor_SetAiState(Actor *actor, int aiState)
{
    Script_PrepareSub(&actor->script2, ((int *)actor->aiStates)[aiState]);
    actor->aiFlags = actor->aiFlags & ~1;
    actor->aiState = aiState;
    actor->aiSubState = 0;
    Actor_ResetAiDash(actor);
    Actor_ResetAiPause(actor);
    Actor_RestartAiCycle(actor);
}
}
