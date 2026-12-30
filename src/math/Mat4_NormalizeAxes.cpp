#include "game/vec.h"
#include "game/mat4_funcs.h"

extern "C" float __builtin_allegrex_sqrt_s(float);

int Mat4_NormalizeAxes(Mat4 *matrix)
{
    float lengthX = __builtin_allegrex_sqrt_s(
        matrix->m[0] * matrix->m[0] + matrix->m[1] * matrix->m[1] + matrix->m[2] * matrix->m[2]);
    float lengthY = __builtin_allegrex_sqrt_s(
        matrix->m[4] * matrix->m[4] + matrix->m[5] * matrix->m[5] + matrix->m[6] * matrix->m[6]);
    float lengthZ = __builtin_allegrex_sqrt_s(
        matrix->m[8] * matrix->m[8] + matrix->m[9] * matrix->m[9] + matrix->m[10] * matrix->m[10]);
    if (lengthX == 0.0f || lengthY == 0.0f || lengthZ == 0.0f)
        return 0;
    matrix->m[0] /= lengthX;
    matrix->m[1] /= lengthX;
    matrix->m[2] /= lengthX;
    matrix->m[4] /= lengthY;
    matrix->m[5] /= lengthY;
    matrix->m[6] /= lengthY;
    matrix->m[8] /= lengthZ;
    matrix->m[9] /= lengthZ;
    matrix->m[10] /= lengthZ;
    return 1;
}
