#include "game/actor.h"

typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
void Actor_StartFade(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void Actor_ClearInvisible(Actor *actor)
{
  if ((actor->stateFlags & 0x10000) != 0) {
    Actor_StartFade(actor,0,0xffffffff,0);
    actor->resource.alpha = 0xff;
    actor->resource.flags = actor->resource.flags | 0x40;
    actor->stateFlags = actor->stateFlags & 0xfffeffff;
  }
  return;
}
