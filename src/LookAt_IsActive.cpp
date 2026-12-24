#include "game/actor_motion.h"

extern "C" {

typedef int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
s32 LookAt_IsActive(ActorMotion *arg0)
{
  s32 temp_a1;
  s32 temp_a3;
  s32 var_a2;
  ;
  var_a2 = 0;
  if (((((arg0->state != (-1)) && (arg0->disabled != 1)) && (arg0->held != 1)) && (((temp_a3 = *((s32 *) (((s8 *) arg0->actor) + 0x14)), (temp_a3 < 0x39) != 0)) || (temp_a3 >= 0x98))) && (((arg0->x.current != 0.0f) || (arg0->y.current != 0.0f)) || (arg0->state != 3)))
  {
    var_a2 = 1;
  }
  return var_a2 & 0xFF;
}

}
