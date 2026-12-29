#include "game/actor_motion.h"
#include "game/angle_funcs.h"
#include "game/libc_funcs.h"
#include "game/look_turn_funcs.h"

static const float TURN_STEP = 5.0f;
static const float TURN_LIMIT = 60.0f;

MotionAxis *LookTurn_Ctor(MotionAxis *axis)
{
    axis->duration = 0;
    axis->origin = 0.0f;
    axis->current = 0.0f;
    axis->f8 = 0.0f;
    axis->goal = 0.0f;
    axis->elapsed = 0;
    axis->start = 0.0f;
    axis->target = 0.0f;
    axis->base = 0.0f;
    axis->ease = TURN_EASE_LINEAR;
    axis->yawDir = TURN_DIR_NONE;
    axis->pitchDir = TURN_DIR_NONE;
    return axis;
}

void LookTurn_Return(MotionAxis *axis)
{
    if (axis->current < 0.0f) {
        axis->current += TURN_STEP;
        if (axis->current > 0.0f)
            axis->current = 0.0f;
    } else if (axis->current > 0.0f) {
        axis->current -= TURN_STEP;
        if (axis->current < 0.0f)
            axis->current = 0.0f;
    }
}

void LookTurn_StepYaw(MotionAxis *axis, int dir, unsigned char inRange, unsigned char returnAtLimit)
{
    axis->yawDir = dir;
    if (dir == TURN_DIR_POSITIVE) {
        if (axis->current < 0.0f) {
            axis->current += TURN_STEP;
        } else if (Angle_Diff(axis->goal, axis->origin) > TURN_LIMIT) {
            if (returnAtLimit == 1) {
                LookTurn_Return(axis);
            } else {
                float angle = Angle_Wrap360(axis->origin + axis->current);
                axis->current = Angle_AbsDiff(axis->goal, angle) < TURN_STEP ? TURN_LIMIT : axis->current + TURN_STEP;
            }
        } else if (inRange) {
            axis->current += TURN_STEP;
            float distance = Angle_AbsDiff(axis->goal, axis->origin);
            if (distance < fabs(axis->current))
                axis->current = distance <= 0.0f ? -distance : distance;
        } else {
            LookTurn_Return(axis);
        }
    } else if (dir == TURN_DIR_NEGATIVE) {
        if (axis->current > 0.0f) {
            axis->current -= TURN_STEP;
        } else if (Angle_Diff(axis->goal, axis->origin) < -TURN_LIMIT) {
            if (returnAtLimit == 1) {
                LookTurn_Return(axis);
            } else {
                float angle = Angle_Wrap360(axis->origin + axis->current);
                axis->current = Angle_AbsDiff(axis->goal, angle) < TURN_STEP ? -TURN_LIMIT : axis->current - TURN_STEP;
            }
        } else if (inRange) {
            axis->current -= TURN_STEP;
            float distance = Angle_AbsDiff(axis->goal, axis->origin);
            if (distance < fabs(axis->current))
                axis->current = distance < 0.0f ? distance : -distance;
        } else {
            LookTurn_Return(axis);
        }
    }
    if (axis->current > TURN_LIMIT)
        axis->current = TURN_LIMIT;
    else if (axis->current < -TURN_LIMIT)
        axis->current = -TURN_LIMIT;
}

void LookTurn_StepPitch(MotionAxis *axis, int dir, bool inRange, bool returnAtLimit)
{
    axis->pitchDir = dir;
    if (dir == TURN_DIR_POSITIVE) {
        if (axis->current < 0) {
            axis->current += TURN_STEP;
            if (axis->current > 0)
                axis->current = 0;
        } else {
            float distance = Angle_Diff(axis->goal, axis->origin);
            float limit = TURN_LIMIT;
            if (distance > limit) {
                if (returnAtLimit == 1) {
                    LookTurn_Return(axis);
                } else {
                    float angle = Angle_Wrap360(axis->origin + axis->current);
                    float next;
                    if (Angle_AbsDiff(axis->goal, angle) < TURN_STEP) {
                        next = limit;
                    } else {
                        next = axis->current;
                        next += TURN_STEP;
                    }
                    axis->current = next;
                }
            } else if (inRange) {
                axis->current += TURN_STEP;
                float absolute = Angle_AbsDiff(axis->goal, axis->origin);
                if (absolute < fabs(axis->current))
                    axis->current = absolute;
            } else {
                LookTurn_Return(axis);
            }
        }
    } else if (dir == TURN_DIR_NEGATIVE) {
        if (axis->current > 0) {
            axis->current -= TURN_STEP;
            if (axis->current < 0)
                axis->current = 0;
        } else {
            float distance = Angle_Diff(axis->goal, axis->origin);
            float limit = -TURN_LIMIT;
            if (distance < limit) {
                if (returnAtLimit == 1) {
                    LookTurn_Return(axis);
                } else {
                    float angle = Angle_Wrap360(axis->origin + axis->current);
                    float next;
                    if (Angle_AbsDiff(axis->goal, angle) < TURN_STEP) {
                        next = limit;
                    } else {
                        next = axis->current;
                        next -= TURN_STEP;
                    }
                    axis->current = next;
                }
            } else if (inRange) {
                axis->current -= TURN_STEP;
                float absolute = Angle_AbsDiff(axis->goal, axis->origin);
                if (absolute < fabs(axis->current))
                    axis->current = -absolute;
            } else {
                LookTurn_Return(axis);
            }
        }
    }
}

static inline int NextFrame(const int &elapsed, const int &duration)
{
    int frame;
    if (elapsed < duration)
        frame = elapsed + 1;
    else
        frame = duration;
    return frame;
}

inline void EaseTowardsGoal(MotionAxis *axis, int dir, float distance)
{
    if (dir == TURN_DIR_NEGATIVE) {
        float angle = LookTurn_Ease(axis);
        axis->current = angle;
        if (distance <= axis->current)
            axis->current = distance;
    } else if (dir == TURN_DIR_POSITIVE) {
        float angle = LookTurn_Ease(axis);
        axis->current = angle;
        if (distance >= axis->current)
            axis->current = distance;
    }
    axis->elapsed = NextFrame(axis->elapsed, axis->duration);
}

void LookTurn_EaseYaw(MotionAxis *axis, int dir, unsigned char enabled)
{
    if (enabled && axis->elapsed < axis->duration) {
        axis->yawDir = dir;
        EaseTowardsGoal(axis, dir, Angle_Diff(axis->goal, axis->origin));
    }
}

void LookTurn_EasePitch(MotionAxis *axis, int dir, unsigned char enabled)
{
    if (enabled && axis->elapsed < axis->duration) {
        float distance = Angle_Diff(axis->goal, axis->origin);
        axis->pitchDir = dir;
        EaseTowardsGoal(axis, dir, distance);
    }
}

unsigned char LookTurn_IsInRange(MotionAxis *axis)
{
    float distance = Angle_AbsDiff(axis->goal, axis->origin);
    if (distance > TURN_LIMIT)
        return 0;
    return 1;
}

int LookTurn_IsDone(MotionAxis *axis)
{
    return axis->elapsed >= axis->duration;
}

float LookTurn_Ease(MotionAxis *axis)
{
    float angle = 0;
    float time = (float)axis->elapsed, length = (float)axis->duration;
    switch (axis->ease) {
    case TURN_EASE_LINEAR:
        angle = axis->start + (axis->target - axis->start) * (time / length);
        break;
    case TURN_EASE_OUT: {
        float start = axis->start, count = length + 1.0f, left = length * 2.0f - time;
        float target = axis->target;
        angle = start + ((((left + 1.0f) * time) * 0.5f) * (target - start)) / ((count * length) * 0.5f);
        break;
    }
    case TURN_EASE_IN:
        angle = axis->start +
                ((((time - 1.0f) * time) * 0.5f) * (axis->target - axis->start)) / (((length - 1.0f) * length) * 0.5f);
        break;
    }
    return angle;
}
