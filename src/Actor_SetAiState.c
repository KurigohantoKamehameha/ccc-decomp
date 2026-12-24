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

void Actor_SetAiState(Actor *param_1,int param_2)

{
  Script_PrepareSub( (char *)&param_1->script2,*(undefined4 *)(param_1->aiStates + param_2 * 4));
  param_1->aiFlags = param_1->aiFlags & 0xfffffffe;
  param_1->aiState = param_2;
  param_1->aiSubState = 0;
  Actor_ResetAiDash(param_1);
  Actor_ResetAiPause(param_1);
  func_0882A5C8(param_1);
  return;
}
