#include "game/vec.h"
#include "game/mat4_funcs.h"

extern "C" float __builtin_allegrex_sqrt_s(float);

int Mat4_NormalizeAxes(Mat4 *matrix)
{
    float la = __builtin_allegrex_sqrt_s(
        matrix->m[0] * matrix->m[0] + matrix->m[1] * matrix->m[1] + matrix->m[2] * matrix->m[2]);
    float lb = __builtin_allegrex_sqrt_s(
        matrix->m[4] * matrix->m[4] + matrix->m[5] * matrix->m[5] + matrix->m[6] * matrix->m[6]);
    float lc = __builtin_allegrex_sqrt_s(
        matrix->m[8] * matrix->m[8] + matrix->m[9] * matrix->m[9] + matrix->m[10] * matrix->m[10]);
    if (la == 0.0f || lb == 0.0f || lc == 0.0f)
        return 0;
    matrix->m[0] /= la;
    matrix->m[1] /= la;
    matrix->m[2] /= la;
    matrix->m[4] /= lb;
    matrix->m[5] /= lb;
    matrix->m[6] /= lb;
    matrix->m[8] /= lc;
    matrix->m[9] /= lc;
    matrix->m[10] /= lc;
    return 1;
}
