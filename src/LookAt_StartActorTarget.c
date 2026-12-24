#include "game/vec.h"
#include "game/actor_motion.h"
extern void LookAt_RefreshTarget(ActorMotion *, Vec3W *, Vec3W *);

void LookAt_StartActorTarget(ActorMotion *state, int mode, const Vec3W *position,
                   const Vec3W *vector)
{
    state->mode = mode;
    (*(Vec3W *)&state->position) = *position;
    (*(Vec3W *)&state->rotation) = *vector;
    state->active = 1;
    LookAt_RefreshTarget(state, ((Vec3W *)&state->ownerPos), ((Vec3W *)&state->ownerRot));
}
