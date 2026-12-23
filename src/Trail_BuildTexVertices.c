#include "game/funcs.h"
#include "game/protos.h"
struct ArrItem {
    float p0[3];
    float p1[3];
    float f18;
    unsigned char f1C;
    char pad[3];
};
struct Obj {
    struct ArrItem *arr;
    unsigned int count;
    float f8;
};
struct Vtx {
    float p[3];
    float u;
    float v;
    unsigned char a;
    char pad[3];
};
struct Col {
    unsigned char r, g, b, a;
};
void sceVfpuMemcpy(void *, void *, int);
int Trail_BuildTexVertices(struct Obj *s, struct Vtx *out, struct Col *col) {
    float inv8 = 1.0f / s->f8;
    float inv18 = 0.0f;
    unsigned int i;
    int total = 0;
    for (i = 0; i < s->count; i++) {
        if (s->arr[i].f1C) {
            inv18 = 1.0f / s->arr[i].f18;
            break;
        }
    }
    for (i = 0; i < s->count; i++) {
        if (s->arr[i].f1C) {
            unsigned char a;
            float u;
            sceVfpuMemcpy(out[total].p, s->arr[i].p0, 0xC);
            Vfpu_Vec3Sub(out[total + 1].p, s->arr[i].p0, s->arr[i].p1);
            a = (unsigned char)(int)((float)col->a * (1.0f - s->arr[i].f18 * inv18));
            out[total].a = a;
            out[total + 1].a = a;
            u = s->arr[i].f18 * inv8;
            out[total].v = 0.0f;
            out[total + 1].v = 1.0f;
            out[total].u = u;
            out[total + 1].u = u;
            total += 2;
        }
    }
    return total;
}
