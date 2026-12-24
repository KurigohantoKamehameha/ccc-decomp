#include "game/actor.h"

void Actor_StartFade(int param_1,unsigned int param_2,unsigned int param_3,unsigned int param_4);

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
