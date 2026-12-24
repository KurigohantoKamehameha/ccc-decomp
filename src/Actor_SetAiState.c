#include "game/funcs.h"
#include "game/script.h"
#include "game/actor.h"

void Actor_ResetAiDash(int param_1);
void Actor_ResetAiPause(int param_1);
void func_0882A5C8(int param_1);

void Actor_SetAiState(Actor *actor,int aiState)
{
  Script_PrepareSub( (char *)&actor->script2,*(unsigned int *)(actor->aiStates + aiState * 4));
  actor->aiFlags = actor->aiFlags & 0xfffffffe;
  actor->aiState = aiState;
  actor->aiSubState = 0;
  Actor_ResetAiDash(actor);
  Actor_ResetAiPause(actor);
  func_0882A5C8(actor);
  return;
}
