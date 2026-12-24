#include "game/actor_motion.h"

extern "C" {

typedef int s32;
typedef signed char s8;
typedef float f32;
inline s8 *inline_fn(void *arg0)
{
  return ((s8 *) arg0) + 0x28;
}

void LookAt_ResetTurns(ActorMotion *arg0)
{
  arg0->x.origin = (f32) arg0->offset.x;
  arg0->x.current = 0.0f;
  arg0->x.elapsed = 0;
  arg0->x.duration = 0;
  arg0->x.start = 0.0f;
  *((f32 *) (((s8 *) arg0) + ((unsigned short) 0x2C))) = 0.0f;
  arg0->x.goal = 0.0f;
  *((f32 *) inline_fn(arg0)) = 0;
  arg0->y.origin = (f32) arg0->offset.y;
  arg0->y.current = 0.0f;
  arg0->y.elapsed = 0;
  arg0->y.duration = 0;
  arg0->y.start = 0.0f;
  arg0->y.base = 0;
  arg0->y.goal = 0.0f;
  arg0->y.target = 0.0f;
}

}
