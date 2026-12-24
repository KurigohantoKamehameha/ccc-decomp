#include "game/vec.h"
#include "game/mat4_funcs.h"

struct S1;

struct S1 {
    char pad0[0x20];
    float m20;
    float m21;
    float m22;
    float m23;
};

Mat4 *Mat4_ScaleRow2(Mat4 *p0, const void *p1Arg, float x0)
{
    S1 *p1 = (S1 *)p1Arg;
    p0->m[8] = (p1->m20 * x0);
    p0->m[9] = (p1->m21 * x0);
    p0->m[10] = (p1->m22 * x0);
    p0->m[11] = (p1->m23 * x0);
    return p0;
}
