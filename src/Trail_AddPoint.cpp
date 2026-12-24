#include "game/vec.h"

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

extern "C" {
int Trail_CountActive(Trail *);
float Vec3_DistanceSq(Vec3 *, Vec3 *);
float Vec3_Distance(Vec3 *, Vec3 *);
void Mat4_TransformDir(Vec3 *, Vec3 *, float *);
void sceVfpuMemset(void *, int, int);
float Vfpu_Sqrtf(float);
void Vfpu_Vec3Normalize(Vec3 *, Vec3 *);
void Vfpu_Vec3Scale(Vec3 *, Vec3 *, float);
void Vfpu_Vec3Sub(Vec3 *, Vec3 *, Vec3 *);
void Vfpu_Vec3Add(Vec3 *, Vec3 *, Vec3 *);
}

extern "C" void Trail_AddPoint(Trail *trail, float *m, float width, float maxLen)
{
    float dist = 0.0f;
    Vec3 dir = {0.0f, 1.0f, 0.0f};
    int last = 0;
    int i;
    if (trail->flags & 1) {
        Vec3 pos;
        pos.x = m[12];
        pos.y = m[13];
        pos.z = m[14];
        float *mat = m;
        trail->flags &= ~1;
        int cnt = Trail_CountActive(trail);
        if (cnt != 0) {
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
                        sceVfpuMemset(&trail->seg[i], 0, sizeof(Seg));
                        break;
                    }
                }
                return;
            }
        }
        Mat4_TransformDir(&dir, &trail->axis, mat);
        Vfpu_Vec3Normalize(&dir, &dir);
        Vfpu_Vec3Scale(&dir, &dir, width);
        Seg *cur;
        if (cnt == 0) {
            cur = &trail->seg[0];
        } else {
            if ((unsigned int)(last + 1) >= (unsigned int)trail->n)
                return;
            cur = &trail->seg[last + 1];
        }
        cur->dir = dir;
        cur->pos = pos;
        cur->active = 1;
        if (cnt + 1 < 2)
            return;
        Seg *next = &trail->seg[last + 1];
        Seg *seg = next - 1;
        dist = (dist == 0.0f) ? Vec3_Distance(&next->pos, &seg->pos) : Vfpu_Sqrtf(dist);
        maxLen *= 0.5f;
        for (;;) {
            if (seg->len + dist > maxLen) {
                float over = seg->len + dist - maxLen;
                Vec3 d;
                Vfpu_Vec3Sub(&d, &seg[1].pos, &seg->pos);
                Vfpu_Vec3Normalize(&d, &d);
                Vfpu_Vec3Scale(&d, &d, over);
                Vfpu_Vec3Add(&d, &seg->pos, &d);
                seg->pos = d;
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
