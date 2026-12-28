#include "game/cam_anim_funcs.h"
#include "game/cam_track.h"
#include "game/camera.h"
#include "game/libc_funcs.h"
#include "game/vec.h"
#include "game/vec3_funcs.h"
#include "game/vec_copy.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"

using namespace vec_ops_plain;

#define RELOCATE(keys) keys = keys ? (CamKey *)((int)keys + (int)&keys) : 0

void CamAnim_Relocate(CamAnim *camAnim)
{
    int i;
    if (camAnim == 0)
        return;
    if (camAnim->flags & CAM_ANIM_RELOCATED)
        return;
    for (i = 0; i < 3; i++) {
        RELOCATE(camAnim->position[i].keys);
        RELOCATE(camAnim->look[i].keys);
        RELOCATE(camAnim->rotation[i].keys);
    }
    RELOCATE(camAnim->fov.keys);
    RELOCATE(camAnim->roll.keys);
    camAnim->flags |= CAM_ANIM_RELOCATED;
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
            // Original bug: next still holds the key of the last axis when this one has no later key.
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
            // Same mistake as in CamAnim_SamplePosition.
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

float CamAnim_SampleFocalLength(CamTrack *camTrack, float time)
{
    CamKey *prev = 0, *next = 0;
    float result = 35.0f;
    int i;
    if (camTrack) {
        if (camTrack->end < time)
            time = camTrack->end;
        for (i = 0; i < camTrack->count; i++) {
            if (!(camTrack->keys[i].time <= time)) {
                next = &camTrack->keys[i];
                break;
            }
            prev = &camTrack->keys[i];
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

void CamAnim_Apply(CamAnim *anim, Camera *view, float *time, Vec3WA *origin, bool loop, float angle)
{
    Vec3WA p, s, d, n, base, up, dir, rel;
    Vec3WA *pup = &up;
    float length = (float)anim->length;
    if (loop) {
        if (length < *time)
            *time = 0.0f;
    } else {
        if (length < *time)
            *time = length;
    }
    CamAnim_SamplePosition((Vec3 *)&p, anim->position, *time);
    base = p;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    CamAnim_SamplePosition((Vec3 *)&d, anim->look, *time);
    Add(s, d, *origin);
    Add(p, s, base);
    *(Vec3WA *)&view->eye = p;
    Sub(d, *(Vec3WA *)&view->eye, *origin);
    rel = d;
    Vec3_RotateAxis((Vec3W *)&d, (Vec3W *)&rel, (Vec3W *)&up, angle);
    dir = d;
    Normalize(n, dir);
    Vec3WA *pn = &n;
    Scale(s, *pn, Length(rel));
    Add(d, *origin, s);
    *(Vec3WA *)&view->eye = d;
    if (anim->flags & CAM_ANIM_HAS_ANGLES) {
        Vec3WA q, u, angles;
        Mat44A matrix;
        Vec4A transformed, f;
        Vec3WA v;
        CamAnim_SampleAngles((Vec3 *)&angles, anim->rotation, *time);
        Vfpu_Mat4Identity(&matrix);
        sceVfpuMatrix4RotX(&matrix, &matrix, angles.x * 0.017453292f);
        sceVfpuMatrix4RotY(&matrix, &matrix, angles.y * 0.017453292f);
        sceVfpuMatrix4RotZ(&matrix, &matrix, angles.z * 0.017453292f);
        float negDistance = -Length(rel);
        f.x = 0.0f;
        f.y = 0.0f;
        f.z = negDistance;
        f.w = 0.0f;
        Vec4A *pf = &f;
        Vfpu_Mat4TransformVec4(&transformed, &matrix, pf);
        float x = transformed.x, y = transformed.y, z = transformed.z;
        v.x = x;
        v.y = y;
        v.z = z;
        Vec3WA *pv = &v;
        Vec3_RotateAxis((Vec3W *)&q, (Vec3W *)pv, (Vec3W *)&up, angle);
        dir = q;
        Normalize(u, dir);
        Vec3WA *pu = &u;
        Add(q, *(Vec3WA *)&view->eye, *pu);
        *(Vec3WA *)&view->target = q;
    } else {
        Vec3WA q, u, v, w;
        Vec3WA *pq = &q;
        CamAnim_SamplePosition((Vec3 *)&v, anim->rotation, *time);
        Add(u, v, *origin);
        Add(q, u, base);
        *(Vec3WA *)&view->target = q;
        Sub(v, *(Vec3WA *)&view->target, *origin);
        rel = v;
        Vec3_RotateAxis((Vec3W *)&v, (Vec3W *)&rel, (Vec3W *)&up, angle);
        dir = v;
        Normalize(w, dir);
        Vec3WA *pw = &w;
        Scale(u, *pw, Length(rel));
        Add(v, *origin, u);
        *(Vec3WA *)&view->target = v;
    }
    {
        float aspect = 1.7647059f;
        float focalLength = CamAnim_SampleFocalLength(&anim->fov, *time);
        focalLength = atanf(35.991871f / (focalLength * 2.0f)) * 2.0f;
        view->fov = atanf(tanf(focalLength * 0.5f) / aspect) * 2.0f;
    }
    if (anim->flags & CAM_ANIM_HAS_ANGLES) {
        Vec3WA angles;
        CamAnim_SampleAngles((Vec3 *)&angles, anim->rotation, *time);
        view->roll = -angles.z;
    } else {
        view->roll = -CamAnim_SampleFocalLength(&anim->roll, *time);
    }
    view->dirty |= 2;
    view->dirty |= 1;
}
