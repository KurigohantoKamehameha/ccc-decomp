#include "game/vec.h"
#include "game/mat4_funcs.h"

struct S1;

struct S1 {
    float m00;
    float m01;
    float m02;
    float m03;
};

Mat4 *Mat4_ScaleRow0(Mat4 *p0, const void *p1Arg, float x0)
{
    S1 *p1 = (S1 *)p1Arg;
    p0->m[0] = (p1->m00 * x0);
    p0->m[1] = (p1->m01 * x0);
    p0->m[2] = (p1->m02 * x0);
    p0->m[3] = (p1->m03 * x0);
    return p0;
}
