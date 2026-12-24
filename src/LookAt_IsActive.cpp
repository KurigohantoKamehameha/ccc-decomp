#include "game/actor_motion.h"

extern "C" {

typedef int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
s32 LookAt_IsActive(ActorMotion *motion)
{
  s32 temp_a1;
  s32 temp_a3;
  s32 var_a2;
  ;
  var_a2 = 0;
  if (((((motion->state != (-1)) && (motion->disabled != 1)) && (motion->held != 1)) && (((temp_a3 = *((s32 *) (((s8 *) motion->actor) + 0x14)), (temp_a3 < 0x39) != 0)) || (temp_a3 >= 0x98))) && (((motion->x.current != 0.0f) || (motion->y.current != 0.0f)) || (motion->state != 3)))
  {
    var_a2 = 1;
  }
  return var_a2 & 0xFF;
}

}
