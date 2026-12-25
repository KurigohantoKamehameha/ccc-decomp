#include "game/actor.h"
#include "game/actor_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/vec_copy.h"
#include "game/vec_ops.h"

using namespace vec_ops;

void Actor_SwapWithPartner(const AnyVec3 *source, const AnyVec3 *target, Actor *actor)
{
    if ((actor->flags & ACTOR_IS_MASTER) && actor->partner) {
        Pos3W toActor, toPartner, t;
        Pos3W *pt = &t;
        Sub(toActor, *(const Pos3W *)source, *(Pos3W *)&actor->position);
        Sub(toPartner, *(const Pos3W *)source, *(Pos3W *)&actor->partner->position);
        if (LengthSquared(toActor) < LengthSquared(toPartner)) {
            Pos3W delta = *(Pos3W *)&actor->partner->position;
            Actor_SetPosVec(actor->partner, (Pos3W *)&actor->position);
            Actor_SetPosVec(actor, &delta);
            Sub(t, *(const Pos3W *)target, *(Pos3W *)&actor->position);
            delta = t;
            Actor_SetRotY(actor, sceVfpuScalarAtan2(delta.x, delta.z));
            Sub(t, *(const Pos3W *)target, *(Pos3W *)&actor->partner->position);
            delta = t;
            Actor_SetRotY(actor->partner, sceVfpuScalarAtan2(delta.x, delta.z));
        }
    }
}
