#include "game/actor_motion.h"

extern "C" {

typedef int s32;
typedef signed char s8;
typedef float f32;
inline s8 *inline_fn(void *arg0)
{
  return ((s8 *) arg0) + 0x28;
}

void LookAt_ResetTurns(ActorMotion *motion)
{
  motion->x.origin = (f32) motion->offset.x;
  motion->x.current = 0.0f;
  motion->x.elapsed = 0;
  motion->x.duration = 0;
  motion->x.start = 0.0f;
  *((f32 *) (((s8 *) motion) + ((unsigned short) 0x2C))) = 0.0f;
  motion->x.goal = 0.0f;
  *((f32 *) inline_fn(motion)) = 0;
  motion->y.origin = (f32) motion->offset.y;
  motion->y.current = 0.0f;
  motion->y.elapsed = 0;
  motion->y.duration = 0;
  motion->y.start = 0.0f;
  motion->y.base = 0;
  motion->y.goal = 0.0f;
  motion->y.target = 0.0f;
}

}
