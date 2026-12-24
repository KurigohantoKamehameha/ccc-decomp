#include "game/funcs.h"
#include "game/protos.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern int g_Camera;
void GameCamera_SetRoll(void * p0, float p1);
void GameCamera_StartRollStep(void * p0, int p1, float p2);
int BattleUnit_CheckCond();

int BattleUnit_StartRoll(float param_1,int unit,int rollFrames,int param_4)
{
  int iVar1;

  if ((rollFrames < 0) || (iVar1 = Battle_Get(), iVar1 == 0)) {
    return 0;
  }
  iVar1 = BattleUnit_CheckCond(unit,param_4);
  if (iVar1 != 0) {
    if (rollFrames == 0) {
      GameCamera_SetRoll(g_Camera,param_1);
    }
    else {
      GameCamera_StartRollStep(g_Camera,rollFrames,param_1);
    }
  }
  return iVar1;
}
