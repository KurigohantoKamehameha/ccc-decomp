#include "game/actor_motion.h"
#include "game/look_turn_funcs.h"

extern "C" {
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
}
