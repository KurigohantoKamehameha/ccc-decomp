#include "game/mat4_funcs.h"
#include "game/trail.h"
#include "game/trail_funcs.h"
#include "game/vec.h"
#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"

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
            for (i = trail->count - 1; i >= 0; i--) {
                if (trail->segments[i].active) {
                    dist = Vec3_DistanceSq(&pos, &trail->segments[i].a);
                    last = i;
                    break;
                }
            }
            if (dist == 0.0f) {
                for (i = 0; (unsigned int)i < (unsigned int)trail->count; i++) {
                    if (trail->segments[i].active) {
                        sceVfpuMemset((unsigned char *)&trail->segments[i], 0, sizeof(TrailSegment));
                        break;
                    }
                }
                return;
            }
        }
        Mat4_TransformDir((float *)&dir, (const float *)&trail->axis, mat);
        Vfpu_Vec3Normalize(&dir, &dir);
        Vfpu_Vec3Scale(&dir, &dir, width);
        TrailSegment *cur;
        if (activeCount == 0) {
            cur = &trail->segments[0];
        } else {
            if ((unsigned int)(last + 1) >= (unsigned int)trail->count)
                return;
            cur = &trail->segments[last + 1];
        }
        cur->b = dir;
        cur->a = pos;
        cur->active = 1;
        if (activeCount + 1 < 2)
            return;
        TrailSegment *next = &trail->segments[last + 1];
        TrailSegment *seg = next - 1;
        dist = (dist == 0.0f) ? Vec3_Distance(&next->a, &seg->a) : Vfpu_Sqrtf(dist);
        maxLen *= 0.5f;
        for (;;) {
            if (seg->length + dist > maxLen) {
                float over = seg->length + dist - maxLen;
                Vec3 delta;
                Vfpu_Vec3Sub(&delta, &seg[1].a, &seg->a);
                Vfpu_Vec3Normalize(&delta, &delta);
                Vfpu_Vec3Scale(&delta, &delta, over);
                Vfpu_Vec3Add(&delta, &seg->a, &delta);
                seg->a = delta;
                seg->length = maxLen;
                for (i = 0; (unsigned int)i < (unsigned int)trail->count; i++) {
                    if (&trail->segments[i] >= seg)
                        break;
                    trail->segments[i].active = 0;
                }
                break;
            }
            seg->length += dist;
            if (seg == trail->segments)
                break;
            seg--;
        }
        for (i = trail->count - 1; i >= 0; i--) {
            if (trail->segments[i].active) {
                trail->length = trail->segments[i].length;
            }
        }
    }
}
