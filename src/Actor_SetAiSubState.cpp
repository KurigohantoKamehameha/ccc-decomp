#include "game/actor.h"
#include "game/script.h"

extern "C" {
void Actor_ResetAiDash(Actor *);
void Actor_ResetAiPause(Actor *);
int Actor_RestartAiCycle(Actor *);

int Actor_SetAiSubState(Actor *actor, int aiSubState)
{
    actor->aiSubState = aiSubState;
    actor->aiFlags = actor->aiFlags & ~1;
    Script_PrepareSub(&actor->script2, ((int *)actor->aiStates)[actor->aiState]);
    Actor_ResetAiDash(actor);
    Actor_ResetAiPause(actor);
    return Actor_RestartAiCycle(actor);
}
}
