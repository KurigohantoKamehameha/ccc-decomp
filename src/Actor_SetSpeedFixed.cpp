#include "game/actor.h"

extern "C" {

typedef int s32;
typedef signed char s8;
typedef float f32;
void Actor_SetSpeedFixed(Actor *actor, s32 speed)
{
 actor->resource.motionRate = (f32) ((((f32) speed) * 0.00390625f) * 2.0f);
  actor->script.speed = speed;
}

}
