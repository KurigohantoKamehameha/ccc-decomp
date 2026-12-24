#include "game/actor.h"

void LookAt_Init(float param_1, void * param_2, int param_3, unsigned int param_4, unsigned int param_5);
int LookAt_SetPendingFlag1();

void Actor_InitLookAtNpc(Actor *actor,unsigned int param_2)
{
  void *p0;

  p0 = (void *)((char *)&actor->motion);
  actor->resource.shapeMotion = p0;
  LookAt_Init(10.0,p0, (char *)&actor->resource,actor,param_2);
  LookAt_SetPendingFlag1(p0);
  return;
}
