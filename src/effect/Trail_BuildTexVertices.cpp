#include "game/color.h"
#include "game/trail.h"
#include "game/vfpu_funcs.h"

extern "C" {
struct ArrItem {
    float position[3];
    float offset[3];
    float age;
    unsigned char active;
    char pad[3];
};

struct TrailView {
    float p[3];
    float u;
    float v;
    unsigned char a;
    char pad[3];
};

int Trail_BuildTexVertices(Trail *trail, TrailView *out, Rgba *col, int arg3)
{
    float inv8 = 1.0f / trail->length;
    float inv18 = 0.0f;
    unsigned int i;
    int total = 0;
    for (i = 0; i < trail->count; i++) {
        if (((struct ArrItem *)trail->segments)[i].active) {
            inv18 = 1.0f / ((struct ArrItem *)trail->segments)[i].age;
            break;
        }
    }
    for (i = 0; i < trail->count; i++) {
        if (((struct ArrItem *)trail->segments)[i].active) {
            unsigned char a;
            float u;
            sceVfpuMemcpy((unsigned int *)out[total].p,
                (const unsigned int *)(((struct ArrItem *)trail->segments)[i].position), 0xC);
            Vfpu_Vec3Sub(out[total + 1].p, ((struct ArrItem *)trail->segments)[i].position,
                ((struct ArrItem *)trail->segments)[i].offset);
            a = (unsigned char)(int)((float)col->a * (1.0f - ((struct ArrItem *)trail->segments)[i].age * inv18));
            out[total].a = a;
            out[total + 1].a = a;
            u = ((struct ArrItem *)trail->segments)[i].age * inv8;
            out[total].v = 0.0f;
            out[total + 1].v = 1.0f;
            out[total].u = u;
            out[total + 1].u = u;
            total += 2;
        }
    }
    return total;
}
}
