#include "game/cam_anim_funcs.h"
#include "game/cam_track.h"
#include "game/vec.h"

#define RELOCATE(keys) keys = keys ? (CamKey *)((int)keys + (int)&keys) : 0

void CamAnim_Relocate(CamAnim *camAnim)
{
    int i;
    if (camAnim == 0)
        return;
    if (camAnim->flags & 1)
        return;
    for (i = 0; i < 3; i++) {
        RELOCATE(camAnim->position[i].keys);
        RELOCATE(camAnim->look[i].keys);
        RELOCATE(camAnim->rotation[i].keys);
    }
    RELOCATE(camAnim->fov.keys);
    RELOCATE(camAnim->roll.keys);
    camAnim->flags |= 1;
}

void CamAnim_SamplePosition(Vec3 *out, CamTrack *camTrack, float t)
{
    float v[3];
    CamKey *next = 0;
    int c;
    CamTrack *track;
    float *o;
    v[2] = 0.0f;
    v[1] = 0.0f;
    v[0] = 0.0f;
    if (camTrack) {
        for (c = 0, track = camTrack, o = v; c < 3; c++, track++, o++) {
            float time = t;
            CamKey *prev = 0;
            int i;
            if ((float)track->end < time)
                time = (float)track->end;
            for (i = 0; i < track->count; i++) {
                if ((float)track->keys[i].time > time) {
                    next = &track->keys[i];
                    break;
                }
                prev = &track->keys[i];
            }
            if (!prev)
                prev = next;
            else if (!next)
                next = prev;
            if (prev && next) {
                float d = (float)(next->time - prev->time);
                if (d == 0.0f)
                    d = 1.0f;
                *o = prev->value + (next->value - prev->value) / d * (time - (float)prev->time);
            }
        }
    }
    out->x = v[0] * 0.01f;
    out->y = v[1] * 0.01f;
    out->z = v[2] * 0.01f;
}

void CamAnim_SampleAngles(Vec3 *out, CamTrack *camTrack, float t)
{
    float v[3];
    CamKey *next = 0;
    int c;
    CamTrack *track;
    float *o;
    v[2] = 0.0f;
    v[1] = 0.0f;
    v[0] = 0.0f;
    if (camTrack) {
        for (c = 0, track = camTrack, o = v; c < 3; c++, track++, o++) {
            float time = t;
            CamKey *prev = 0;
            int i;
            if ((float)track->end < time)
                time = (float)track->end;
            for (i = 0; i < track->count; i++) {
                if ((float)track->keys[i].time > time) {
                    next = &track->keys[i];
                    break;
                }
                prev = &track->keys[i];
            }
            if (!prev)
                prev = next;
            else if (!next)
                next = prev;
            if (prev && next) {
                float d = (float)(next->time - prev->time);
                if (d == 0.0f)
                    d = 1.0f;
                *o = prev->value + (next->value - prev->value) / d * (time - (float)prev->time);
            }
        }
    }
    out->x = v[0];
    out->y = v[1];
    out->z = v[2];
}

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
