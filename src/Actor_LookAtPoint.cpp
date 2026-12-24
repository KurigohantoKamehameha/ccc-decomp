#include "game/vec.h"
#include "game/actor_funcs.h"
#include "game/look_at_funcs.h"

void Actor_LookAtPoint(Actor *actor, float x, float y, float z)
{
    struct Vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    LookAt_SetPointTarget((ActorMotion *)&actor->motion.vtable, (Vec3W *)&v);
}
