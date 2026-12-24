#include "game/vec.h"
#include "game/actor_motion.h"
#include "game/look_at_funcs.h"

extern "C" {
void LookAt_StartActorTarget(ActorMotion *state, int mode, const Vec3W *position, const Vec3W *vector)
{
    state->mode = mode;
    (*(Vec3W *)&state->position) = *position;
    (*(Vec3W *)&state->rotation) = *vector;
    state->active = 1;
    LookAt_RefreshTarget(state, (const Vec4 *)((Vec3W *)&state->ownerPos), (const Vec4 *)((Vec3W *)&state->ownerRot));
}
}
