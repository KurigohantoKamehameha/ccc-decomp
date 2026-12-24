#include "game/vec.h"
#include "game/mat4_funcs.h"

extern "C" {
void Mat4_InverseTransform(Mat44 *dst, const Mat44 *src)
{
    float c00 = src->m[1][1] * src->m[2][2] - src->m[2][1] * src->m[1][2];
    float c01 = src->m[2][1] * src->m[0][2] - src->m[0][1] * src->m[2][2];
    float c02 = src->m[0][1] * src->m[1][2] - src->m[1][1] * src->m[0][2];
    float c10 = src->m[2][0] * src->m[1][2] - src->m[1][0] * src->m[2][2];
    float c11 = src->m[0][0] * src->m[2][2] - src->m[2][0] * src->m[0][2];
    float c12 = src->m[1][0] * src->m[0][2] - src->m[0][0] * src->m[1][2];
    float c20 = src->m[1][0] * src->m[2][1] - src->m[2][0] * src->m[1][1];
    float c21 = src->m[2][0] * src->m[0][1] - src->m[0][0] * src->m[2][1];
    float c22 = src->m[0][0] * src->m[1][1] - src->m[1][0] * src->m[0][1];
    float det = c00 * src->m[0][0] + c01 * src->m[1][0] + c02 * src->m[2][0];
    if (det == 0.0f) {
        dst->m[0][0] = 1.0f;
        dst->m[0][1] = 0.0f;
        dst->m[0][2] = 0.0f;
        dst->m[0][3] = 0.0f;
        dst->m[1][0] = 0.0f;
        dst->m[1][1] = 1.0f;
        dst->m[1][2] = 0.0f;
        dst->m[1][3] = 0.0f;
        dst->m[2][0] = 0.0f;
        dst->m[2][1] = 0.0f;
        dst->m[2][2] = 1.0f;
        dst->m[2][3] = 0.0f;
        dst->m[3][0] = 0.0f;
        dst->m[3][1] = 0.0f;
        dst->m[3][2] = 0.0f;
        dst->m[3][3] = 1.0f;
    } else {
        float inv = 1.0f / det;
        dst->m[0][0] = c00 * inv;
        dst->m[0][1] = c01 * inv;
        dst->m[0][2] = c02 * inv;
        dst->m[1][0] = c10 * inv;
        dst->m[1][1] = c11 * inv;
        dst->m[1][2] = c12 * inv;
        dst->m[2][0] = c20 * inv;
        dst->m[2][1] = c21 * inv;
        dst->m[2][2] = c22 * inv;
        float tx = -src->m[3][0];
        float ty = -src->m[3][1];
        float tz = -src->m[3][2];
        dst->m[3][0] = tx * dst->m[0][0] + ty * dst->m[1][0] + tz * dst->m[2][0];
        dst->m[3][1] = tx * dst->m[0][1] + ty * dst->m[1][1] + tz * dst->m[2][1];
        dst->m[3][2] = tx * dst->m[0][2] + ty * dst->m[1][2] + tz * dst->m[2][2];
        dst->m[2][3] = 0.0f;
        dst->m[1][3] = 0.0f;
        dst->m[0][3] = 0.0f;
        dst->m[3][3] = 1.0f;
    }
}
}
