#include "game/actor.h"

extern "C" {

typedef int s32;
typedef signed char s8;
typedef float f32;
void Actor_UpdateOverlay(Actor *arg0)
{
  if (arg0->overlayState > 0)
  {
    f32 temp_f12;
    temp_f12 = arg0->overlayTime;
    if (temp_f12 < arg0->overlayLength)
    {
      arg0->overlayTime = (f32) (temp_f12 + 1.0f);
      if (arg0)
      {
      }
      return;
    }
    arg0->overlayState = 2;
  }
}

}
