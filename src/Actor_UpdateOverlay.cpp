#include "game/actor.h"

extern "C" {

void Actor_UpdateOverlay(Actor *actor)
{
  if (actor->overlayState > 0)
  {
    float temp_f12;
    temp_f12 = actor->overlayTime;
    if (temp_f12 < actor->overlayLength)
    {
      actor->overlayTime = (float) (temp_f12 + 1.0f);
      if (actor)
      {
      }
      return;
    }
    actor->overlayState = 2;
  }
}

}
