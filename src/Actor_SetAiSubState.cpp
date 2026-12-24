#include "game/script.h"
#include "game/actor.h"

struct S2 { int scripts[1]; };

extern "C" int Actor_ResetAiDash(Actor*);
extern "C" int Actor_ResetAiPause(Actor*);
extern "C" int Actor_RestartAiCycle(Actor*);
extern "C" int Actor_SetAiSubState(Actor *actor, int aiSubState)
{
    actor->aiSubState = aiSubState;
    actor->aiFlags = (actor->aiFlags & -2);
    Script_PrepareSub((Script *)((char *)&actor->script2), ((S2 *)actor->aiStates)->scripts[actor->aiState]);
    Actor_ResetAiDash(actor);
    Actor_ResetAiPause(actor);
    int result = Actor_RestartAiCycle(actor);
    return result;
}
