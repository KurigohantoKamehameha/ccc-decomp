#include "game/actor_motion.h"

extern "C" int LookTurn_IsDone(MotionAxis* p0){  return ((p0->elapsed < p0->duration) ^ 0x1); }
