#include "game/actor_motion.h"

float LookTurn_Ease(MotionAxis *s)
{
    float result = 0;
    float t = (float)s->elapsed, n = (float)s->duration;
    switch (s->mode) {
    case 0:
        result = s->start + (s->target - s->start) * (t / n);
        break;
    case 1:
        {
            float start = s->start, b = n + 1.0f, a = n * 2.0f - t;
            float endValue = s->target;
            result = start + ((((a + 1.0f) * t) * 0.5f) * (endValue - start)) / ((b * n) * 0.5f);
            break;
        }
    case 2:
        result = s->start + ((((t - 1.0f) * t) * 0.5f) * (s->target - s->start)) / (((n - 1.0f) * n) * 0.5f);
        break;
    }
    return result;
}
