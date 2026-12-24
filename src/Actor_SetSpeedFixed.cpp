#include "game/actor.h"

extern "C" {

void Actor_SetSpeedFixed(Actor *actor, int speed)
{
 actor->resource.motionRate = (float) ((((float) speed) * 0.00390625f) * 2.0f);
  actor->script.speed = speed;
}

}
