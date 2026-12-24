#include "game/cam_track.h"
#include "game/vec.h"
#include "game/cam_anim_funcs.h"

extern "C" {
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
}
