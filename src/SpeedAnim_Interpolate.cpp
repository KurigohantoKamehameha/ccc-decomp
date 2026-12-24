#include "game/key_anim_funcs.h"
#include "game/math_funcs.h"
#include "game/speed_anim_funcs.h"

extern "C" {
struct K {
    char pad[3];
    char flags;
    int pad4;
    float a;
    char pad0C[8];
    float b;
};

struct E {
    int pad[2];
    float v;
};

void SpeedAnim_Interpolate(SpeedKeyAnim *speedKeyAnim, float *o, void *q, unsigned char m, void *c, float f)
{
    int k = ((K *)c)->flags & 0x10;
    if (k == 0) {
        float a = ((K *)c)->a;
        *o = (((K *)c)->b - a) * f + a;
    } else if (k == 0x10) {
        E *e0, *e1, *e2, *e3;
        KeyAnim_GetSplineKeys((int)((void *)speedKeyAnim), (unsigned int)q, m, (unsigned int *)&e0, (unsigned int *)&e1, (unsigned int *)&e2, (unsigned int *)&e3);
        *o = Math_CatmullRom(e0->v, e1->v, e2->v, e3->v, f);
    }
}
}
