#include "game/actor.h"
#include "game/mat4_axes.h"

extern "C" {
void Actor_PruneStepEffects(Actor *, int);
int BgField_Get(void);
int BgField_IsHidden(int);
void Actor_GetPos(Actor *, Vec4A *);
int Flag_Get(int);
float Motion_GetLength(void *);
void Model_GetWorldMatrixById(Model *, int, Mat4Axes *);
void Actor_SpawnFootprints(Actor *, int, int);
void Actor_PlayFootstep(Actor *, int);
}

inline float GetMotionLength(void *motion) { return Motion_GetLength(motion); }

inline float GetTimeLeft(const Actor *actor)
{
    if (!actor->model.motion)
        return 0.0f;
    if (!(actor->model.frame < GetMotionLength(actor->model.motion)))
        return 0.0f;
    return GetMotionLength(actor->model.motion) - actor->model.frame;
}

extern "C" void Actor_UpdateFootsteps(Actor *actor, int air)
{
    int inAir = air;
    Vec4A position;
    Mat4Axes matrix;
    int step = 0;
    Actor_PruneStepEffects(actor, inAir);
    if (ACTOR_STATE_INVISIBLE & actor->stateFlags)
        return;
    float limit, height;
    float value;
    int bgField = BgField_Get();
    if (bgField && BgField_IsHidden(bgField))
        return;
    Actor_GetPos(actor, &position);
    if (Flag_Get(0x60)) {
        if (actor->motionSet && (actor->action == 1 || actor->action == 2) && (actor->motionSet->flags & 2))
            step = 1;
    } else {
        if (actor->id == 0x9B) {
            if (actor->motionSet && actor->scriptMotion == 3 && GetTimeLeft(actor) == 0.0f)
                step = 1;
        } else if (actor->id == 0x23) {
            if (actor->motionSet && actor->scriptMotion == 0x13A && GetTimeLeft(actor) == 0.0f)
                step = 1;
        }
        if (!step) {
            Model_GetWorldMatrixById(&actor->model, 0x10, &matrix);
            int leftRaised = actor->stateFlags & ACTOR_STATE_FIRST_FOOT_RAISED;
            height = __builtin_allegrex_abs_s(position.y - matrix.pos.y + actor->footRestHeight);
            if (!leftRaised) {
                limit = 0.05f;
                float next = height;
                if (Flag_Get(0x62))
                    limit = 0.025f;
                else if (Flag_Get(0x7E))
                    limit = (actor->id == 0) ? 0.003f : 0.0125f;
                if (next > limit)
                    actor->stateFlags |= ACTOR_STATE_FIRST_FOOT_RAISED;
            } else {
                float temp = height;
                limit = 0.025f;
                if (Flag_Get(0x62))
                    limit = 0.0125f;
                else if (Flag_Get(0x7E))
                    limit = (actor->id == 0) ? 0.003f : 0.005f;
                if (limit > temp) {
                    actor->stateFlags &= ~ACTOR_STATE_FIRST_FOOT_RAISED;
                    step = 1;
                }
            }
            Model_GetWorldMatrixById(&actor->model, 0x13, &matrix);
            height = __builtin_allegrex_abs_s(position.y - matrix.pos.y + actor->footRestHeight);
            if (!(ACTOR_STATE_SECOND_FOOT_RAISED & actor->stateFlags)) {
                limit = 0.05f;
                if (Flag_Get(0x62))
                    limit = 0.025f;
                else if (Flag_Get(0x7E))
                    limit = (!actor->id ? 0.006f : 0.0125f);
                value = height;
                if (value > limit)
                    actor->stateFlags |= ACTOR_STATE_SECOND_FOOT_RAISED;
            } else {
                limit = 0.025f;
                if (Flag_Get(0x62))
                    limit = 0.0125f;
                else if (Flag_Get(0x7E))
                    limit = (actor->id == 0) ? 0.003f : 0.005f;
                float local = height;
                if (limit > local) {
                    actor->stateFlags &= ~ACTOR_STATE_SECOND_FOOT_RAISED;
                    step = 1;
                }
            }
        }
        Actor_SpawnFootprints(actor, inAir, step);
    }
    Actor_PlayFootstep(actor, step);
}
