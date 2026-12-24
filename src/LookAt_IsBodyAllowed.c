#include "game/actor_motion.h"

int LookAt_ReadBodyYaw();

int LookAt_IsBodyAllowed(ActorMotion *motion)
{
  int iVar1;

  if ((motion->model == 0) || ((motion->flags & 0x20) != 0)) {
    return 0;
  }
  iVar1 = 1;
  switch(motion->motionId) {
  case 0xd:
  case 0xe:
  case 0x28:
  case 0x29:
  case 0x2a:
    iVar1 = 0;
  }
  if (iVar1 == 0) {
    LookAt_ReadBodyYaw(motion);
  }
  return iVar1;
}
