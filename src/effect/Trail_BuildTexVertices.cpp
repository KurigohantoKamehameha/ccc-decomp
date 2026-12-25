#include "game/color.h"
#include "game/trail.h"
#include "game/trail_funcs.h"
#include "game/vfpu_funcs.h"

struct TrailView {
    Vec3 pos;
    float u;
    float v;
    unsigned char a;
    char pad[3];
};

int Trail_BuildTexVertices(Trail *trail, TrailView *out, Rgba *color, int arg3)
{
    float invLength = 1.0f / trail->length;
    float invAge = 0.0f;
    unsigned int i;
    int total = 0;
    for (i = 0; i < trail->count; i++) {
        if (trail->segments[i].active) {
            invAge = 1.0f / trail->segments[i].length;
            break;
        }
    }
    for (i = 0; i < trail->count; i++) {
        if (trail->segments[i].active) {
            unsigned char alpha;
            float u;
            sceVfpuMemcpy((unsigned int *)&out[total].pos, (const unsigned int *)&trail->segments[i].a, 0xC);
            Vfpu_Vec3Sub(&out[total + 1].pos, &trail->segments[i].a, &trail->segments[i].b);
            alpha = (unsigned char)(int)((float)color->a * (1.0f - trail->segments[i].length * invAge));
            out[total].a = alpha;
            out[total + 1].a = alpha;
            u = trail->segments[i].length * invLength;
            out[total].v = 0.0f;
            out[total + 1].v = 1.0f;
            out[total].u = u;
            out[total + 1].u = u;
            total += 2;
        }
    }
    return total;
}
