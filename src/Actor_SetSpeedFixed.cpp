#include "game/actor.h"

extern "C" {

typedef int s32;
typedef signed char s8;
typedef float f32;
void Actor_SetSpeedFixed(Actor *arg0, s32 arg1)
{
 arg0->resource.motionRate = (f32) ((((f32) arg1) * 0.00390625f) * 2.0f);
  arg0->script.speed = arg1;
}

}
