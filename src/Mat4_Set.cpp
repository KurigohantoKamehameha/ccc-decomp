#include "game/mat4_funcs.h"

extern "C" {
float *Mat4_Set(Mat4A *mArg, float a, float b, float c, float d, float e, float f, float g, float h, float i, float j, float k, float l, float n, float o, float p, float q)
{
    float *m = (float *)mArg;
    m[0] = a;
    m[1] = b;
    m[2] = c;
    m[3] = d;
    m[4] = e;
    m[5] = f;
    m[6] = g;
    m[7] = h;
    m[8] = i;
    m[9] = j;
    m[10] = k;
    m[11] = l;
    m[12] = n;
    m[13] = o;
    m[14] = p;
    m[15] = q;
    return m;
}
}
