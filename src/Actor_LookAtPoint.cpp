#include "game/vec.h"
#include "game/actor.h"
extern "C" void LookAt_SetPointTarget(void *, struct Vec4 *);
extern "C" void Actor_LookAtPoint(struct Actor *s, float x, float y, float z){ struct Vec4 v; v.x = x; v.y = y; v.z = z; LookAt_SetPointTarget(&s->motion.vtable, &v); }
