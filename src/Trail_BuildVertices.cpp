#include "game/color.h"
#include "game/trail.h"
#include "game/vfpu_funcs.h"

extern "C" {
typedef struct Seg {
    float a[3];
    float b[3];
    float len;
    unsigned char on;
} Seg;

typedef struct TrailView {
    float pos[3];
    char pad[8];
    unsigned char a;
} TrailView;

int Trail_BuildVertices(Trail *t, TrailView *v, Rgba *rgba, int arg3)
{
    float inv = 0.0f;
    int cnt = 0;
    unsigned int i;
    for (i = 0; i < t->count; i++) {
        if (((Seg *)t->segments)[i].on) {
            inv = 1.0f / ((Seg *)t->segments)[i].len;
            break;
        }
    }
    for (i = 0; i < t->count; i++) {
        if (((Seg *)t->segments)[i].on) {
            unsigned char a;
            sceVfpuMemcpy((unsigned int *)&v[cnt], (const unsigned int *)(((Seg *)t->segments)[i].a), 12);
            Vfpu_Vec3Sub(&v[cnt + 1], ((Seg *)t->segments)[i].a, ((Seg *)t->segments)[i].b);
            a = rgba->a * (1.0f - ((Seg *)t->segments)[i].len * inv);
            v[cnt].a = a;
            v[cnt + 1].a = a;
            cnt += 2;
        }
    }
    return cnt;
}
}
