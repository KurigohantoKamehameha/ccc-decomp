#include "game/cam_track.h"
#include "game/cam_anim_funcs.h"

extern "C" {
typedef struct T {
    int max;
    int n;
    CamKey *p;
} T;

float CamAnim_SampleFocalLength(CamTrack *camTrack, float x)
{
    CamKey *lo = 0, *hi = 0;
    float r = 35.0f;
    int i;
    if ((T *)camTrack) {
        if (((T *)camTrack)->max < x)
            x = ((T *)camTrack)->max;
        for (i = 0; i < ((T *)camTrack)->n; i++) {
            if (!(((T *)camTrack)->p[i].time <= x)) {
                hi = &((T *)camTrack)->p[i];
                break;
            }
            lo = &((T *)camTrack)->p[i];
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
