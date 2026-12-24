#include "game/model.h"

extern "C" {
float Motion_GetLength(int);
void Model_AdvanceMotion(Model *);
}

void Model_AdvanceMotion(Model *a)
{
    if (!((int)a->data))
        return;
    float d = a->speed * a->speedScale;
    if (((int)a->motion)) {
        if (a->blend != 1.0f) {
            a->blend += a->blendStep;
            if (!(a->blend < 1.0f)) {
                a->blend = 1.0f;
                a->frame = a->nextFrame;
            }
        }
        a->frame += d;
    } else {
        a->frame += d;
    }
    if (!((int)a->motion))
        return;
    {
        float end = Motion_GetLength(((int)a->motion));
        float h, lo, cur, hi, l;
        h = a->rangeEnd;
        cur = a->frame;
        hi = end;
        lo = 0.0f;
        l = a->rangeStart;
        if (!(h < 0.0f))
            hi = h;
        if (!(l < 0.0f))
            lo = l;
        if (a->loop) {
            if (cur > hi) {
                a->frame = lo;
                cur = lo;
            }
            if (cur < lo)
                a->frame = hi;
        } else {
            if (cur > hi)
                a->frame = hi;
        }
    }
}
