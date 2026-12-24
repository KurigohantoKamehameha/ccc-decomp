#include "game/color.h"
#include "game/funcs.h"
#include "game/protos.h"
#include "game/trail.h"

extern "C" {
typedef struct Seg {
    float a[3];
    float b[3];
    float len;
    unsigned char on;
} Seg;

typedef struct Vtx {
    float pos[3];
    char pad[8];
    unsigned char a;
} Vtx;

void sceVfpuMemcpy(void *, const void *, int);

int Trail_BuildVertices(Trail *t, Vtx *v, Rgba *rgba)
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
            sceVfpuMemcpy(&v[cnt], ((Seg *)t->segments)[i].a, 12);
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
