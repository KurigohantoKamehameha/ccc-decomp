#include "game/mat4_funcs.h"

extern "C" {
void memcpy_fast(void *, const void *, unsigned int);

float *Mat4_TransformPoint(float *out, const float *in, const float *m)
{
    float v[3];
    memcpy_fast(v, in, 0xC);
    out[0] = m[0] * v[0] + m[4] * v[1] + m[8] * v[2] + m[12];
    out[1] = m[1] * v[0] + m[5] * v[1] + m[9] * v[2] + m[13];
    out[2] = m[2] * v[0] + m[6] * v[1] + m[10] * v[2] + m[14];
    return out;
}
}
