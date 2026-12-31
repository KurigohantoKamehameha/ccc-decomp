#include "game/mat4_funcs.h"
#include "game/mat4_globals.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
}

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

struct V4 {
    float v[4];

    const float &x() const { return v[0]; }

    const float &y() const { return v[1]; }

    const float &z() const { return v[2]; }
};

struct M {
    V4 r[4];
};

inline const V4 &Row(const M *matrix, int index)
{
    return matrix->r[index];
}

float Mat4_GetPitch(const Mat4 *matrix)
{
    const M *rows = (const M *)matrix;
    float pitch;
    float limit = Row(rows, 1).z() * Row(rows, 2).y();
    if (limit != 1.0f && limit != -1.0f)
        pitch = sceVfpuScalarAtan2(
            -Row(rows, 2).y(), Vfpu_Sqrtf(Row(rows, 2).x() * Row(rows, 2).x() + Row(rows, 2).z() * Row(rows, 2).z()));
    else
        pitch = Row(rows, 2).y() * -1.5707964f;
    return pitch;
}

float Mat4_GetYaw(void *matrixArg)
{
    M *matrix = (M *)matrixArg;
    float sine = Row(matrix, 1).z() * Row(matrix, 2).y();
    if (sine != 1.0f && sine != -1.0f)
        return sceVfpuScalarAtan2(Row(matrix, 2).x(), Row(matrix, 2).z());
    return 0.0f;
}

float Mat4_GetRoll(void *matrix)
{
    float sine = Row((M *)matrix, 1).z() * Row((M *)matrix, 2).y();
    if (sine != 1.0f && sine != -1.0f) {
        const float &side = Row((M *)matrix, 0).y();
        return sceVfpuScalarAtan2(side, Row((M *)matrix, 1).y());
    }
    return 0.0f;
}

float *Mat4_Set(Mat4A *matrixArg, float a, float b, float c, float d, float e, float f, float g, float h, float i,
    float j, float k, float l, float n, float o, float p, float q)
{
    float *out = (float *)matrixArg;
    out[0] = a;
    out[1] = b;
    out[2] = c;
    out[3] = d;
    out[4] = e;
    out[5] = f;
    out[6] = g;
    out[7] = h;
    out[8] = i;
    out[9] = j;
    out[10] = k;
    out[11] = l;
    out[12] = n;
    out[13] = o;
    out[14] = p;
    out[15] = q;
    return out;
}

float Mat4_Determinant(Mat4 *matrix)
{
    return Vfpu_Mat4Determinant(matrix);
}

Mat4 Mat4_Inverse(Mat4 *matrix)
{
    Vec4 det;
    Mat4 inverse;
    det.x = Mat4_Determinant(matrix);
    if (det.x == 0.0f)
        return g_IdentityMatrix;
    sceVfpuMatrix4Inverse2(&inverse, &det.x, matrix);
    return inverse;
}

void Mat4_SetScale(float *m, float x, float y, float z)
{
    m[0] = x;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = y;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = z;
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 1.0f;
}

void Mat4_InitGlobalIdentity(void)
{
    Mat4_Set((Mat4A *)((float *)&g_IdentityMatrix), 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
}

void Mat4_Identity(Mat4 *matrix)
{
    Vfpu_Mat4Identity(matrix);
}

float *Mat4_TransformPoint(float *out, const float *in, const float *matrix)
{
    float point[3];
    sceVfpuMemcpy((unsigned int *)point, (const unsigned int *)in, 0xC);
    out[0] = matrix[0] * point[0] + matrix[4] * point[1] + matrix[8] * point[2] + matrix[12];
    out[1] = matrix[1] * point[0] + matrix[5] * point[1] + matrix[9] * point[2] + matrix[13];
    out[2] = matrix[2] * point[0] + matrix[6] * point[1] + matrix[10] * point[2] + matrix[14];
    return out;
}

float *Mat4_TransformDir(float *out, const float *in, const float *matrix)
{
    float dir[3];
    sceVfpuMemcpy((unsigned int *)dir, (const unsigned int *)in, 0xC);
    out[0] = matrix[0] * dir[0] + matrix[4] * dir[1] + matrix[8] * dir[2];
    out[1] = matrix[1] * dir[0] + matrix[5] * dir[1] + matrix[9] * dir[2];
    out[2] = matrix[2] * dir[0] + matrix[6] * dir[1] + matrix[10] * dir[2];
    return out;
}

Mat4 *Mat4_FromAxisAngle(Mat4 *out, const void *unused, Vec4 *result, float angle)
{
#ifdef CCC_PORT
    // Callers pass three numbers. A large one behind them would make the axis vanish.
    struct Vec4 axis = {result->x, result->y, result->z, 0.0f};
#else
    struct Vec4 axis = *result;
#endif
    struct Vec4 unitAxis, quat;
    struct Mat4 matrix;
    Vfpu_Vec4Normalize(&unitAxis, &axis);
    Vfpu_QuatFromAxisAngle(&quat, &unitAxis, angle);
    Vfpu_QuatToMat4(&matrix, &quat);
    *out = matrix;
    return out;
}

Mat4 *Mat4_RotateYXZ(Mat4 *out, Mat4 *in, float x, float y, float z)
{
    struct Mat4 rotX, rotY, rotZ, yx, yxz;
    sceVfpuMatrix4RotY(&rotY, 0, y);
    sceVfpuMatrix4RotX(&rotX, 0, x);
    sceVfpuMatrix4RotZ(&rotZ, 0, z);
    Vfpu_Mat4Mul(&yx, &rotY, &rotX);
    Vfpu_Mat4Mul(&yxz, &yx, &rotZ);
    Vfpu_Mat4Mul(out, in, &yxz);
    return out;
}

void Mat4_RotateLocalXYZ(Mat4 *out, Mat4 *matrix, float x, float y, float z)
{
    Mat4 rotation;
    Vfpu_Mat4Identity(&rotation);
    sceVfpuMatrix4RotX(&rotation, &rotation, x);
    sceVfpuMatrix4RotY(&rotation, &rotation, y);
    sceVfpuMatrix4RotZ(&rotation, &rotation, z);
    Vfpu_Mat4Mul(matrix, matrix, &rotation);
    *out = *matrix;
}

void Mat4_RotateLocalXZY(Mat4 *out, Mat4 *matrix, float x, float y, float z)
{
    Mat4 rotation;
    Vfpu_Mat4Identity(&rotation);
    sceVfpuMatrix4RotX(&rotation, &rotation, x);
    sceVfpuMatrix4RotZ(&rotation, &rotation, z);
    sceVfpuMatrix4RotY(&rotation, &rotation, y);
    Vfpu_Mat4Mul(matrix, matrix, &rotation);
    *out = *matrix;
}

void Mat4_RotateLocalYXZ(Mat4 *out, Mat4 *matrix, float x, float y, float z)
{
    Mat4 rotation;
    Vfpu_Mat4Identity(&rotation);
    sceVfpuMatrix4RotY(&rotation, &rotation, y);
    sceVfpuMatrix4RotX(&rotation, &rotation, x);
    sceVfpuMatrix4RotZ(&rotation, &rotation, z);
    Vfpu_Mat4Mul(matrix, matrix, &rotation);
    *out = *matrix;
}

void Mat4_RotateLocalYZX(Mat4 *out, Mat4 *matrix, float x, float y, float z)
{
    Mat4 rotation;
    Vfpu_Mat4Identity(&rotation);
    sceVfpuMatrix4RotY(&rotation, &rotation, y);
    sceVfpuMatrix4RotZ(&rotation, &rotation, z);
    sceVfpuMatrix4RotX(&rotation, &rotation, x);
    Vfpu_Mat4Mul(matrix, matrix, &rotation);
    *out = *matrix;
}

void Mat4_RotateLocalZXY(Mat4 *out, Mat4 *matrix, float x, float y, float z)
{
    Mat4 rotation;
    Vfpu_Mat4Identity(&rotation);
    sceVfpuMatrix4RotZ(&rotation, &rotation, z);
    sceVfpuMatrix4RotX(&rotation, &rotation, x);
    sceVfpuMatrix4RotY(&rotation, &rotation, y);
    Vfpu_Mat4Mul(matrix, matrix, &rotation);
    *out = *matrix;
}

void Mat4_RotateLocalZYX(Mat4 *out, Mat4 *matrix, float x, float y, float z)
{
    Mat4 rotation;
    Vfpu_Mat4Identity(&rotation);
    sceVfpuMatrix4RotZ(&rotation, &rotation, z);
    sceVfpuMatrix4RotY(&rotation, &rotation, y);
    sceVfpuMatrix4RotX(&rotation, &rotation, x);
    Vfpu_Mat4Mul(matrix, matrix, &rotation);
    *out = *matrix;
}

Mat4 *Mat4_ScaleRow0(Mat4 *matrix, Vec4A *source, float scale)
{
    matrix->m[0] = (source->x * scale);
    matrix->m[1] = (source->y * scale);
    matrix->m[2] = (source->z * scale);
    matrix->m[3] = (source->w * scale);
    return matrix;
}

struct ScaleRow1View;

struct ScaleRow1View {
    char pad0[0x10];
    float m10;
    float m11;
    float m12;
    float m13;
};

Mat4 *Mat4_ScaleRow1(Mat4 *matrix, const void *source, float scale)
{
    ScaleRow1View *row = (ScaleRow1View *)source;
    matrix->m[4] = (row->m10 * scale);
    matrix->m[5] = (row->m11 * scale);
    matrix->m[6] = (row->m12 * scale);
    matrix->m[7] = (row->m13 * scale);
    return matrix;
}

struct ScaleRow2View;

struct ScaleRow2View {
    char pad0[0x20];
    float m20;
    float m21;
    float m22;
    float m23;
};

Mat4 *Mat4_ScaleRow2(Mat4 *matrix, const void *source, float scale)
{
    ScaleRow2View *row = (ScaleRow2View *)source;
    matrix->m[8] = (row->m20 * scale);
    matrix->m[9] = (row->m21 * scale);
    matrix->m[10] = (row->m22 * scale);
    matrix->m[11] = (row->m23 * scale);
    return matrix;
}

void Mat4_RotateY(Mat4 *matrix, float angle)
{
    sceVfpuMatrix4RotY(matrix, matrix, angle);
}
