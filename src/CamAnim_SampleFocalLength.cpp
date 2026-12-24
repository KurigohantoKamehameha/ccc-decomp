#include "game/cam_track.h"

extern "C" {
typedef struct T {
    int max;
    int n;
    CamKey *p;
} T;

float CamAnim_SampleFocalLength(T *t, float x)
{
    CamKey *lo = 0, *hi = 0;
    float r = 35.0f;
    int i;
    if (t) {
        if (t->max < x)
            x = t->max;
        for (i = 0; i < t->n; i++) {
            if (!(t->p[i].time <= x)) {
                hi = &t->p[i];
                break;
            }
            lo = &t->p[i];
        }
        if (!lo)
            lo = hi;
        else if (!hi)
            hi = lo;
        if (lo && hi) {
            float d = hi->time - lo->time;
            if (d == 0.0f)
                d = 1.0f;
            r = lo->value + (hi->value - lo->value) / d * (x - lo->time);
        }
    }
    return r;
}
}
