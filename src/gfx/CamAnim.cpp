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
    float values[3];
    CamKey *next = 0;
    int axis;
    CamTrack *track;
    float *o;
    values[2] = 0.0f;
    values[1] = 0.0f;
    values[0] = 0.0f;
    if (camTrack) {
        for (axis = 0, track = camTrack, o = values; axis < 3; axis++, track++, o++) {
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
                float span = (float)(next->time - prev->time);
                if (span == 0.0f)
                    span = 1.0f;
                *o = prev->value + (next->value - prev->value) / span * (time - (float)prev->time);
            }
        }
    }
    out->x = values[0] * 0.01f;
    out->y = values[1] * 0.01f;
    out->z = values[2] * 0.01f;
}

void CamAnim_SampleAngles(Vec3 *out, CamTrack *camTrack, float t)
{
    float values[3];
    CamKey *next = 0;
    int axis;
    CamTrack *track;
    float *o;
    values[2] = 0.0f;
    values[1] = 0.0f;
    values[0] = 0.0f;
    if (camTrack) {
        for (axis = 0, track = camTrack, o = values; axis < 3; axis++, track++, o++) {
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
                float span = (float)(next->time - prev->time);
                if (span == 0.0f)
                    span = 1.0f;
                *o = prev->value + (next->value - prev->value) / span * (time - (float)prev->time);
            }
        }
    }
    out->x = values[0];
    out->y = values[1];
    out->z = values[2];
}

typedef struct T {
    int max;
    int n;
    CamKey *p;
} T;

float CamAnim_SampleFocalLength(CamTrack *camTrack, float time)
{
    CamKey *prev = 0, *next = 0;
    float result = 35.0f;
    int i;
    if ((T *)camTrack) {
        if (((T *)camTrack)->max < time)
            time = ((T *)camTrack)->max;
        for (i = 0; i < ((T *)camTrack)->n; i++) {
            if (!(((T *)camTrack)->p[i].time <= time)) {
                next = &((T *)camTrack)->p[i];
                break;
            }
            prev = &((T *)camTrack)->p[i];
        }
        if (!prev)
            prev = next;
        else if (!next)
            next = prev;
        if (prev && next) {
            float span = next->time - prev->time;
            if (span == 0.0f)
                span = 1.0f;
            result = prev->value + (next->value - prev->value) / span * (time - prev->time);
        }
    }
    return result;
}
