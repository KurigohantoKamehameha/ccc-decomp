#include "game/model_funcs.h"

struct S1;

struct S1 {
    char pad0[0x80];
    int mode;
    int time;
    int duration;
    int current;
    int from;
    int to;
    int step;
};

void Model_StartColorTween(int p0, int p1, int p2, int p3, int p4, int p5, int p6)
{
    S1 *r0 = (S1 *)Model_GetMaterialTween((Model *)p0, (const char *)p1);
    if (r0 == 0) {
        return;
    }
    r0->mode = p2;
    r0->time = 0;
    r0->duration = p3;
    r0->from = p4;
    r0->to = p5;
    r0->step = p6;
    r0->current = p4;
    return;
}
