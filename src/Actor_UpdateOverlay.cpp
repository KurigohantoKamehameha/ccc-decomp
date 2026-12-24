#include "game/actor.h"

extern "C" {

typedef int s32;
typedef signed char s8;
typedef float f32;
void Actor_UpdateOverlay(Actor *actor)
{
  if (actor->overlayState > 0)
  {
    f32 temp_f12;
    temp_f12 = actor->overlayTime;
    if (temp_f12 < actor->overlayLength)
    {
      actor->overlayTime = (f32) (temp_f12 + 1.0f);
      if (actor)
      {
      }
      return;
    }
    actor->overlayState = 2;
  }
}

}
