#include "game/vec.h"

struct K {
    char pad[3];
    char flags;
    int pad4;
    Vec3 a0;
    Vec3 a1;
    char pad20[8];
    Vec3 b0;
    Vec3 b1;
};

struct E {
    int pad[2];
    Vec3 v0;
    Vec3 v1;
};

extern "C" void Vfpu_Vec3Lerp(void *, void *, void *, float);
extern "C" void KeyAnim_GetSplineKeys(void *, void *, unsigned char, E **, E **, E **, E **);
extern "C" void sceVfpuVector3Hermite(void *, void *, void *, void *, void *, float);

extern "C" void EmitterShapeAnim_Interpolate(void *p, void *o1, void *o2, void *q, unsigned char m, K *c, float f)
{
    int k = c->flags & 0x10;
    if (k == 0) {
        Vfpu_Vec3Lerp(o1, &c->a0, &c->b0, f);
        Vfpu_Vec3Lerp(o2, &c->a1, &c->b1, f);
    } else if (k == 0x10) {
        E *e0, *e1, *e2, *e3;
        KeyAnim_GetSplineKeys(p, q, m, &e0, &e1, &e2, &e3);
        sceVfpuVector3Hermite(o1, &e0->v0, &e1->v0, &e2->v0, &e3->v0, f);
        sceVfpuVector3Hermite(o2, &e0->v1, &e1->v1, &e2->v1, &e3->v1, f);
    }
}
