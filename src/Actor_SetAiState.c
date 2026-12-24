#include "game/funcs.h"
#include "game/script.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
void Actor_ResetAiDash(int param_1);
void Actor_ResetAiPause(int param_1);
void func_0882A5C8(int param_1);

void Actor_SetAiState(int param_1,int param_2)

{
  Script_PrepareSub(param_1 + 0x260,*(undefined4 *)(*(int *)(param_1 + 0x93c) + param_2 * 4));
  *(uint *)(param_1 + 0x344) = *(uint *)(param_1 + 0x344) & 0xfffffffe;
  *(int *)(param_1 + 0x348) = param_2;
  *(undefined4 *)(param_1 + 0x34c) = 0;
  Actor_ResetAiDash(param_1);
  Actor_ResetAiPause(param_1);
  func_0882A5C8(param_1);
  return;
}
