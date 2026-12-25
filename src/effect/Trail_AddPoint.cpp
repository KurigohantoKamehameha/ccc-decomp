#include "game/vec.h"
#include "game/mat4_funcs.h"
#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/trail_funcs.h"

struct Seg {
    Vec3 pos;
    Vec3 dir;
    float len;
    unsigned char active;
    char p[3];
};

struct Trail {
    Seg *seg;
    int n;
    float length;
    signed char flags;
    char pD[3];
    Vec3 axis;
};

void Trail_AddPoint(Trail *trail, float *matrix, float width, float maxLen)
{
    float dist = 0.0f;
    Vec3 dir = {0.0f, 1.0f, 0.0f};
    int last = 0;
    int i;
    if (trail->flags & 1) {
        Vec3 pos;
        pos.x = matrix[12];
        pos.y = matrix[13];
        pos.z = matrix[14];
        float *mat = matrix;
        trail->flags &= ~1;
        int activeCount = Trail_CountActive(trail);
        if (activeCount != 0) {
            for (i = trail->n - 1; i >= 0; i--) {
                if (trail->seg[i].active) {
                    dist = Vec3_DistanceSq(&pos, &trail->seg[i].pos);
                    last = i;
                    break;
                }
            }
            if (dist == 0.0f) {
                for (i = 0; (unsigned int)i < (unsigned int)trail->n; i++) {
                    if (trail->seg[i].active) {
                        sceVfpuMemset((unsigned char *)&trail->seg[i], 0, sizeof(Seg));
                        break;
                    }
                }
                return;
            }
        }
        Mat4_TransformDir((float *)&dir, (const float *)&trail->axis, mat);
        Vfpu_Vec3Normalize(&dir, &dir);
        Vfpu_Vec3Scale(&dir, &dir, width);
        Seg *cur;
        if (activeCount == 0) {
            cur = &trail->seg[0];
        } else {
            if ((unsigned int)(last + 1) >= (unsigned int)trail->n)
                return;
            cur = &trail->seg[last + 1];
        }
        cur->dir = dir;
        cur->pos = pos;
        cur->active = 1;
        if (activeCount + 1 < 2)
            return;
        Seg *next = &trail->seg[last + 1];
        Seg *seg = next - 1;
        dist = (dist == 0.0f) ? Vec3_Distance(&next->pos, &seg->pos) : Vfpu_Sqrtf(dist);
        maxLen *= 0.5f;
        for (;;) {
            if (seg->len + dist > maxLen) {
                float over = seg->len + dist - maxLen;
                Vec3 delta;
                Vfpu_Vec3Sub(&delta, &seg[1].pos, &seg->pos);
                Vfpu_Vec3Normalize(&delta, &delta);
                Vfpu_Vec3Scale(&delta, &delta, over);
                Vfpu_Vec3Add(&delta, &seg->pos, &delta);
                seg->pos = delta;
                seg->len = maxLen;
                for (i = 0; (unsigned int)i < (unsigned int)trail->n; i++) {
                    if (&trail->seg[i] >= seg)
                        break;
                    trail->seg[i].active = 0;
                }
                break;
            }
            seg->len += dist;
            if (seg == trail->seg)
                break;
            seg--;
        }
        for (i = trail->n - 1; i >= 0; i--) {
            if (trail->seg[i].active) {
                trail->length = trail->seg[i].len;
            }
        }
    }
}
