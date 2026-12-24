#include "game/actor.h"
#include "game/area_shape.h"
#include "game/design_parts.h"
#include "game/effect.h"

extern "C" {

void Actor_GetPos(Actor *, Vec3WA *);
void Vfpu_Vec3Add(Vec3WA *, const void *, const void *);
void Actor_SetPosVec(Actor *, const void *);
float Actor_GetYaw(Actor *);
void Actor_SetRotationVec(Actor *, const void *);
AreaShape *AreaShape_FindByActor(Actor *);
void LookAt_Unhold(ActorMotion *);
void LookAt_Hold(ActorMotion *);
void LookAt_SyncToPose(ActorMotion *);
void LookAt_SetTurning(ActorMotion *);
void LookAt_ClearTurning(ActorMotion *);
void Actor_GetHeadPos(Actor *, Vec3WA *);
void LookAt_Update(ActorMotion *, Vec3WA *, Vec3W *, float);
inline void AddTo(Vec3WA &p, const Vec3W &b) { Vec3WA t; Vec3WA r; Vfpu_Vec3Add(&r, &p, &b); t.x = r.x; t.y = r.y; t.z = r.z; p = t; }
void Actor_UpdateMovement(Actor *actor)
{
    Vec3WA head;
    ActorMotion *lookAt = &actor->motion;
    if (actor->moveFlags & ACTOR_MOVE_POSITION) {
        Vec3WA p;
        Actor_GetPos(actor, &p);
        AddTo(p, (*(Vec3W *)&actor->velocity));
        Actor_SetPosVec(actor, &p);
    }
    if (actor->moveFlags & ACTOR_MOVE_TURN) {
        Vec3WA r;
        r.x = 0;
        r.y = Actor_GetYaw(actor) + actor->turnSpeed;
        r.z = 0;
        Actor_SetRotationVec(actor, &r);
    }
    if (actor->moving) {
        actor->moveTime += -1.0f;
        if (actor->moveTime <= 0) {
            if (actor->moveFlags & ACTOR_MOVE_TURN) {
                actor->moveFlags &= ~ACTOR_MOVE_TURN;
                actor->turnSpeed = 0;
                Vec3WA r;
                r.x = 0;
                r.y = actor->turnYaw;
                r.z = 0;
                Actor_SetRotationVec(actor, &r);
            }
            if (actor->moveFlags & ACTOR_MOVE_POSITION) {
                actor->moveFlags &= ~ACTOR_MOVE_POSITION;
                Actor_SetPosVec(actor, (Vec3W *)&actor->goal);
            }
            actor->moving = 0;
        }
    }
    float height = 3.0f;
    AreaShape *area = AreaShape_FindByActor(actor);
    if (area && area->shape)
        height = ((DesignMarker *)area->shape)->height;
    if (((actor->options & 1) && (actor->options & ~1) == 0) || actor->motion.ignoreRange == 1)
        LookAt_Unhold(lookAt);
    else {
        LookAt_Hold(lookAt);
        LookAt_SyncToPose(lookAt);
    }
    if (actor->moveFlags & ACTOR_MOVE_TURN)
        LookAt_SetTurning(lookAt);
    else
        LookAt_ClearTurning(lookAt);
    Actor_GetHeadPos(actor, &head);
    LookAt_Update(lookAt, &head, (Vec3W *)&actor->rot, height);
    Effect *effect = (Effect *)actor->fx;
    if (effect)
        effect->color.w = actor->model.alpha / 255.0f;
}
}
