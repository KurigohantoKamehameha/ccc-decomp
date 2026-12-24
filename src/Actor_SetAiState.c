#include "game/actor.h"
#include "game/script.h"

void Actor_ResetAiDash(Actor *);
void Actor_ResetAiPause(Actor *);
void Actor_RestartAiCycle(Actor *);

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
