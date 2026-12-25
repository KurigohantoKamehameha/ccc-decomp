#include "game/actor_motion.h"
#include "game/angle_funcs.h"
#include "game/libc_funcs.h"
#include "game/look_turn_funcs.h"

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
    axis->mode = 0;
    axis->yawDir = -1;
    axis->pitchDir = -1;
    return axis;
}

void LookTurn_Return(MotionAxis *axis)
{
    float temp_f13;
    float temp_f13_2;
    float temp_f13_3;

    temp_f13 = axis->current;
    if (temp_f13 < 0.0f) {
        temp_f13_2 = temp_f13 + 5.0f;
        axis->current = temp_f13_2;
        if (!(temp_f13_2 <= 0.0f)) {
            axis->current = 0.0f;
        }
    } else if (!(temp_f13 <= 0.0f)) {
        temp_f13_3 = temp_f13 - 5.0f;
        axis->current = temp_f13_3;
        if (temp_f13_3 < 0.0f) {
            axis->current = 0.0f;
        }
    }
}

void LookTurn_StepYaw(MotionAxis *axis, int mode, unsigned char b, unsigned char c)
{
    axis->yawDir = mode;
    if (mode == 0) {
        if (axis->current < 0.0f) {
            axis->current += 5.0f;
        } else if (!(Angle_Diff(axis->goal, axis->origin) <= 60.0f)) {
            if (c == 1)
                LookTurn_Return(axis);
            else {
                float t = Angle_Wrap360(axis->origin + axis->current);
                axis->current = Angle_AbsDiff(axis->goal, t) < 5.0f ? 60.0f : axis->current + 5.0f;
            }
        } else if (b) {
            axis->current += 5.0f;
            float d = Angle_AbsDiff(axis->goal, axis->origin);
            if (d < fabs(axis->current))
                axis->current = d <= 0.0f ? -d : d;
        } else
            LookTurn_Return(axis);
    } else if (mode == 1) {
        if (!(axis->current <= 0.0f)) {
            axis->current -= 5.0f;
        } else if (Angle_Diff(axis->goal, axis->origin) < -60.0f) {
            if (c == 1)
                LookTurn_Return(axis);
            else {
                float t = Angle_Wrap360(axis->origin + axis->current);
                axis->current = Angle_AbsDiff(axis->goal, t) < 5.0f ? -60.0f : axis->current - 5.0f;
            }
        } else if (b) {
            axis->current -= 5.0f;
            float d = Angle_AbsDiff(axis->goal, axis->origin);
            if (d < fabs(axis->current))
                axis->current = d < 0.0f ? d : -d;
        } else
            LookTurn_Return(axis);
    }
    if (!(axis->current <= 60.0f))
        axis->current = 60.0f;
    else if (axis->current < -60.0f)
        axis->current = -60.0f;
}

void LookTurn_StepPitch(MotionAxis *axis, int dir, bool wrap, bool keep)
{
    axis->pitchDir = dir;
    if (dir == 0) {
        if (axis->current < 0) {
            axis->current += 5.0f;
            if (axis->current > 0)
                axis->current = 0;
        } else {
            float d = Angle_Diff(axis->goal, axis->origin);
            float lim = 60.0f;
            if (d > lim) {
                if (keep == 1)
                    LookTurn_Return(axis);
                else {
                    float t = Angle_Wrap360(axis->origin + axis->current);
                    float r;
                    if (Angle_AbsDiff(axis->goal, t) < 5.0f)
                        r = lim;
                    else {
                        r = axis->current;
                        r += 5.0f;
                    }
                    axis->current = r;
                }
            } else if (wrap) {
                axis->current += 5.0f;
                float r = Angle_AbsDiff(axis->goal, axis->origin);
                if (r < fabs(axis->current))
                    axis->current = r;
            } else
                LookTurn_Return(axis);
        }
    } else if (dir == 1) {
        if (axis->current > 0) {
            axis->current -= 5.0f;
            if (axis->current < 0)
                axis->current = 0;
        } else {
            float d = Angle_Diff(axis->goal, axis->origin);
            float lim = -60.0f;
            if (d < lim) {
                if (keep == 1)
                    LookTurn_Return(axis);
                else {
                    float t = Angle_Wrap360(axis->origin + axis->current);
                    float r;
                    if (Angle_AbsDiff(axis->goal, t) < 5.0f)
                        r = lim;
                    else {
                        r = axis->current;
                        r -= 5.0f;
                    }
                    axis->current = r;
                }
            } else if (wrap) {
                axis->current -= 5.0f;
                float r = Angle_AbsDiff(axis->goal, axis->origin);
                if (r < fabs(axis->current))
                    axis->current = -r;
            } else
                LookTurn_Return(axis);
        }
    }
}

static inline int NextFrame(const int &current, const int &limit)
{
    int frame;
    if (current < limit) {
        frame = current + 1;
    } else {
        frame = limit;
    }
    return frame;
}

void LookTurn_EaseYaw(MotionAxis *object, int mode, unsigned char enabled)
{
    if (enabled && object->elapsed < object->duration) {
        object->yawDir = mode;
        float sample = Angle_Diff(object->goal, object->origin);
        if (mode == 1) {
            float bound = LookTurn_Ease(object);
            object->current = bound;
            if (sample <= object->current) {
                object->current = sample;
            }
        } else if (mode == 0) {
            float bound = LookTurn_Ease(object);
            object->current = bound;
            if (!(sample < object->current)) {
                object->current = sample;
            }
        }
        object->elapsed = NextFrame(object->elapsed, object->duration);
    }
}

void LookTurn_EasePitch(MotionAxis *object, int mode, unsigned char enabled)
{
    if (enabled && object->elapsed < object->duration) {
        float sample = Angle_Diff(object->goal, object->origin);
        object->pitchDir = mode;
        if (mode == 1) {
            float bound = LookTurn_Ease(object);
            object->current = bound;
            if (sample <= object->current) {
                object->current = sample;
            }
        } else if (mode == 0) {
            float bound = LookTurn_Ease(object);
            object->current = bound;
            if (!(sample < object->current)) {
                object->current = sample;
            }
        }
        object->elapsed = NextFrame(object->elapsed, object->duration);
    }
}

unsigned int LookTurn_IsInRange(MotionAxis *axis)
{
    float fVar1;

    fVar1 = Angle_AbsDiff(axis->goal, axis->origin);
    if (60.0 < fVar1) {
        return 0;
    }
    return 1;
}

int LookTurn_IsDone(MotionAxis *axis)
{
    return ((axis->elapsed < axis->duration) ^ 1);
}

float LookTurn_Ease(MotionAxis *axis)
{
    float result = 0;
    float t = (float)axis->elapsed, n = (float)axis->duration;
    switch (axis->mode) {
    case 0:
        result = axis->start + (axis->target - axis->start) * (t / n);
        break;
    case 1: {
        float start = axis->start, b = n + 1.0f, a = n * 2.0f - t;
        float endValue = axis->target;
        result = start + ((((a + 1.0f) * t) * 0.5f) * (endValue - start)) / ((b * n) * 0.5f);
        break;
    }
    case 2:
        result = axis->start + ((((t - 1.0f) * t) * 0.5f) * (axis->target - axis->start)) / (((n - 1.0f) * n) * 0.5f);
        break;
    }
    return result;
}
