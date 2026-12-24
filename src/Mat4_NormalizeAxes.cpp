#include "game/vec.h"
#include "game/mat4_funcs.h"

extern "C" float __builtin_allegrex_sqrt_s(float);

int Mat4_NormalizeAxes(Mat4 *a0)
{
    float la = __builtin_allegrex_sqrt_s(a0->m[0] * a0->m[0] + a0->m[1] * a0->m[1] + a0->m[2] * a0->m[2]);
    float lb = __builtin_allegrex_sqrt_s(a0->m[4] * a0->m[4] + a0->m[5] * a0->m[5] + a0->m[6] * a0->m[6]);
    float lc = __builtin_allegrex_sqrt_s(a0->m[8] * a0->m[8] + a0->m[9] * a0->m[9] + a0->m[10] * a0->m[10]);
    if (la == 0.0f || lb == 0.0f || lc == 0.0f)
        return 0;
    a0->m[0] /= la;
    a0->m[1] /= la;
    a0->m[2] /= la;
    a0->m[4] /= lb;
    a0->m[5] /= lb;
    a0->m[6] /= lb;
    a0->m[8] /= lc;
    a0->m[9] /= lc;
    a0->m[10] /= lc;
    return 1;
}
