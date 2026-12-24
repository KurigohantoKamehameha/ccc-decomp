#include "game/vec.h"
#include "game/mat4_funcs.h"

struct S1;

struct S1 {
    char pad0[0x10];
    float m10;
    float m11;
    float m12;
    float m13;
};

Mat4 *Mat4_ScaleRow1(Mat4 *p0, const void *p1Arg, float x0)
{
    S1 *p1 = (S1 *)p1Arg;
    p0->m[4] = (p1->m10 * x0);
    p0->m[5] = (p1->m11 * x0);
    p0->m[6] = (p1->m12 * x0);
    p0->m[7] = (p1->m13 * x0);
    return p0;
}
