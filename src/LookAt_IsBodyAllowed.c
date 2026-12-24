#include "game/actor_motion.h"

typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
int LookAt_ReadBodyYaw();

int LookAt_IsBodyAllowed(ActorMotion *param_1)

{
  int iVar1;

  if ((param_1->model == 0) || ((param_1->flags & 0x20) != 0)) {
    return 0;
  }
  iVar1 = 1;
  switch(param_1->f27C) {
  case 0xd:
  case 0xe:
  case 0x28:
  case 0x29:
  case 0x2a:
    iVar1 = 0;
  }
  if (iVar1 == 0) {
    LookAt_ReadBodyYaw(param_1);
  }
  return iVar1;
}
