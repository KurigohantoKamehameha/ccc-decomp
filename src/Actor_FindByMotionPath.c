#include "game/funcs.h"
#include "game/protos.h"
typedef unsigned int undefined4;
typedef unsigned int size_t;
int func_088E4284();
int memset();
int strlen();
void Actor_FindByMotionPath(void *param_1)
{
  size_t sVar1;
  char cStack_111;
  undefined4 uStack_110;
  char acStack_10c[252];
  memset(&uStack_110, 0, 0xff);
  if (sVar1)
  {
  }
  Path_StripExt(param_1, &uStack_110);
  func_088E4284(&uStack_110, &uStack_110);
  ;
  acStack_10c[strlen(acStack_10c) - 5] = '\0';
  Actor_FindByName((int) acStack_10c);
  return;
}
