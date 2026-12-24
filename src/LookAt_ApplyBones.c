#include "game/actor_motion.h"

typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
int LookAt_ReadHeadPose();
int LookAt_SyncBody();
int LookAt_ApplyBody();
int LookAt_ApplyHead();

void LookAt_ApplyBones(ActorMotion *param_1,int param_2)

{
  LookAt_ReadHeadPose((int)param_1,param_2);
  if ((((param_1->flags & 2) == 0) && ((param_1->flags & 8) == 0))
     && (param_1->f23D == '\x01')) {
    LookAt_ApplyBody(param_1);
  }
  else {
    LookAt_SyncBody((int)param_1);
  }
  LookAt_ApplyHead((int)param_1);
  return;
}
