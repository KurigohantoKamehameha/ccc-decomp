#include "game/funcs.h"
#include "game/script.h"
#include "game/actor.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
void Actor_ResetAiDash(int param_1);
void Actor_ResetAiPause(int param_1);
void func_0882A5C8(int param_1);

void Actor_SetAiState(Actor *actor,int aiState)
{
  Script_PrepareSub( (char *)&actor->script2,*(undefined4 *)(actor->aiStates + aiState * 4));
  actor->aiFlags = actor->aiFlags & 0xfffffffe;
  actor->aiState = aiState;
  actor->aiSubState = 0;
  Actor_ResetAiDash(actor);
  Actor_ResetAiPause(actor);
  func_0882A5C8(actor);
  return;
}
