#include "game/cam_anim_funcs.h"
#include "game/cam_track.h"
#include "game/vec.h"

typedef struct Ref {
    int off;
    int pad[2];
} Ref;

typedef struct CamAnim {
    int pad[2];
    Ref a[3];
    Ref b[3];
    Ref c[3];
    Ref d;
    int e;
    int pad2;
    int flags;
} CamAnim;

void CamAnim_Relocate(CamAnim *r)
{
    int i;
    if (r == 0)
        return;
    if (r->flags & 1)
        return;
    for (i = 0; i < 3; i++) {
        r->a[i].off = r->a[i].off ? r->a[i].off + (int)&r->a[i].off : 0;
        r->b[i].off = r->b[i].off ? r->b[i].off + (int)&r->b[i].off : 0;
        r->c[i].off = r->c[i].off ? r->c[i].off + (int)&r->c[i].off : 0;
    }
    r->d.off = r->d.off ? r->d.off + (int)&r->d.off : 0;
    r->e = r->e ? r->e + (int)&r->e : 0;
    r->flags |= 1;
}

void CamAnim_SamplePosition(Vec3 *out, CamTrack *camTrack, float t)
{
    float v[3];
    CamKey *next = 0;
    int c;
    CamTrack *p;
    float *o;
    v[2] = 0.0f;
    v[1] = 0.0f;
    v[0] = 0.0f;
    if (camTrack) {
        for (c = 0, p = camTrack, o = v; c < 3; c++, p++, o++) {
            float time = t;
            CamKey *prev = 0;
            int i;
            if ((float)p->end < time)
                time = (float)p->end;
            for (i = 0; i < p->count; i++) {
                if ((float)p->keys[i].time > time) {
                    next = &p->keys[i];
                    break;
                }
                prev = &p->keys[i];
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
    CamTrack *p;
    float *o;
    v[2] = 0.0f;
    v[1] = 0.0f;
    v[0] = 0.0f;
    if (camTrack) {
        for (c = 0, p = camTrack, o = v; c < 3; c++, p++, o++) {
            float time = t;
            CamKey *prev = 0;
            int i;
            if ((float)p->end < time)
                time = (float)p->end;
            for (i = 0; i < p->count; i++) {
                if ((float)p->keys[i].time > time) {
                    next = &p->keys[i];
                    break;
                }
                prev = &p->keys[i];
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
