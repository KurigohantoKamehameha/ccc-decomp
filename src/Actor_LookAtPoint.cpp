#include "game/vec.h"
#include "game/actor_funcs.h"
extern "C" void LookAt_SetPointTarget(void *, struct Vec4 *);

void Actor_LookAtPoint(Actor *actor, float x, float y, float z)
{
    struct Vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    LookAt_SetPointTarget(&actor->motion.vtable, &v);
}
