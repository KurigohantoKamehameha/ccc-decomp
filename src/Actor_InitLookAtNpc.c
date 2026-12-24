#include "game/actor.h"

typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
void LookAt_Init(float param_1, void * param_2, int param_3, undefined4 param_4, undefined4 param_5);
int func_08810A0C();

void Actor_InitLookAtNpc(Actor *param_1,undefined4 param_2)

{
  void *p0;

  p0 = (void *)((char *)&param_1->motion);
  param_1->resource.shapeMotion = p0;
  LookAt_Init(10.0,p0, (char *)&param_1->resource,param_1,param_2);
  func_08810A0C(p0);
  return;
}
