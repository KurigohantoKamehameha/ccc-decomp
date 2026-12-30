#include "game/mat4_funcs.h"
#include "game/mat4_globals.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
void memcpy_fast(void *, const void *, unsigned int);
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

inline const V4 &row(const M *self, int i)
{
    return self->r[i];
}

float Mat4_GetPitch(const Mat4 *matrix)
{
    const M *m = (const M *)matrix;
    float r;
    float v = row(m, 1).z() * row(m, 2).y();
    if (v != 1.0f && v != -1.0f)
        r = sceVfpuScalarAtan2(
            -row(m, 2).y(), Vfpu_Sqrtf(row(m, 2).x() * row(m, 2).x() + row(m, 2).z() * row(m, 2).z()));
    else
        r = row(m, 2).y() * -1.5707964f;
    return r;
}

float Mat4_GetYaw(void *mArg)
{
    M *m = (M *)mArg;
    float v = row(m, 1).z() * row(m, 2).y();
    if (v != 1.0f && v != -1.0f)
        return sceVfpuScalarAtan2(row(m, 2).x(), row(m, 2).z());
    return 0.0f;
}

float Mat4_GetRoll(void *m)
{
    float v = row((M *)m, 1).z() * row((M *)m, 2).y();
    if (v != 1.0f && v != -1.0f) {
        const float &a = row((M *)m, 0).y();
        return sceVfpuScalarAtan2(a, row((M *)m, 1).y());
    }
    return 0.0f;
}

float *Mat4_Set(Mat4A *mArg, float a, float b, float c, float d, float e, float f, float g, float h, float i, float j,
    float k, float l, float n, float o, float p, float q)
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

float Mat4_Determinant(Mat4 *matrix)
{
    return Vfpu_Mat4Determinant(matrix);
}

Mat4 Mat4_Inverse(Mat4 *matrix)
{
    Vec4 det;
    Mat4 r;
    det.x = Mat4_Determinant(matrix);
    if (det.x == 0.0f)
        return g_IdentityMatrix;
    sceVfpuMatrix4Inverse2(&r, &det.x, matrix);
    return r;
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

float *Mat4_TransformPoint(float *out, const float *in, const float *m)
{
    float v[3];
    memcpy_fast(v, in, 0xC);
    out[0] = m[0] * v[0] + m[4] * v[1] + m[8] * v[2] + m[12];
    out[1] = m[1] * v[0] + m[5] * v[1] + m[9] * v[2] + m[13];
    out[2] = m[2] * v[0] + m[6] * v[1] + m[10] * v[2] + m[14];
    return out;
}

float *Mat4_TransformDir(float *out, const float *in, const float *m)
{
    float v[3];
    memcpy_fast(v, in, 0xC);
    out[0] = m[0] * v[0] + m[4] * v[1] + m[8] * v[2];
    out[1] = m[1] * v[0] + m[5] * v[1] + m[9] * v[2];
    out[2] = m[2] * v[0] + m[6] * v[1] + m[10] * v[2];
    return out;
}

Mat4 *Mat4_FromAxisAngle(Mat4 *out, const void *unused, Vec4 *result, float a)
{
    struct Vec4 t = *result;
    struct Vec4 u, w;
    struct Mat4 matrix;
    Vfpu_Vec4Normalize(&u, &t);
    Vfpu_QuatFromAxisAngle(&w, &u, a);
    Vfpu_QuatToMat4(&matrix, &w);
    *out = matrix;
    return out;
}

Mat4 *Mat4_RotateYXZ(Mat4 *out, Mat4 *in, float x, float y, float z)
{
    struct Mat4 mx, my, mz, t1, t2;
    sceVfpuMatrix4RotY(&my, 0, y);
    sceVfpuMatrix4RotX(&mx, 0, x);
    sceVfpuMatrix4RotZ(&mz, 0, z);
    Vfpu_Mat4Mul(&t1, &my, &mx);
    Vfpu_Mat4Mul(&t2, &t1, &mz);
    Vfpu_Mat4Mul(out, in, &t2);
    return out;
}

void Mat4_RotateLocalXYZ(Mat4 *out, Mat4 *matrix, float x, float y, float z)
{
    Mat4 r;
    Vfpu_Mat4Identity(&r);
    sceVfpuMatrix4RotX(&r, &r, x);
    sceVfpuMatrix4RotY(&r, &r, y);
    sceVfpuMatrix4RotZ(&r, &r, z);
    Vfpu_Mat4Mul(matrix, matrix, &r);
    *out = *matrix;
}

void Mat4_RotateLocalXZY(Mat4 *out, Mat4 *matrix, float x, float y, float z)
{
    Mat4 r;
    Vfpu_Mat4Identity(&r);
    sceVfpuMatrix4RotX(&r, &r, x);
    sceVfpuMatrix4RotZ(&r, &r, z);
    sceVfpuMatrix4RotY(&r, &r, y);
    Vfpu_Mat4Mul(matrix, matrix, &r);
    *out = *matrix;
}

void Mat4_RotateLocalYXZ(Mat4 *out, Mat4 *matrix, float x, float y, float z)
{
    Mat4 r;
    Vfpu_Mat4Identity(&r);
    sceVfpuMatrix4RotY(&r, &r, y);
    sceVfpuMatrix4RotX(&r, &r, x);
    sceVfpuMatrix4RotZ(&r, &r, z);
    Vfpu_Mat4Mul(matrix, matrix, &r);
    *out = *matrix;
}

void Mat4_RotateLocalYZX(Mat4 *out, Mat4 *matrix, float x, float y, float z)
{
    Mat4 r;
    Vfpu_Mat4Identity(&r);
    sceVfpuMatrix4RotY(&r, &r, y);
    sceVfpuMatrix4RotZ(&r, &r, z);
    sceVfpuMatrix4RotX(&r, &r, x);
    Vfpu_Mat4Mul(matrix, matrix, &r);
    *out = *matrix;
}

void Mat4_RotateLocalZXY(Mat4 *out, Mat4 *matrix, float x, float y, float z)
{
    Mat4 r;
    Vfpu_Mat4Identity(&r);
    sceVfpuMatrix4RotZ(&r, &r, z);
    sceVfpuMatrix4RotX(&r, &r, x);
    sceVfpuMatrix4RotY(&r, &r, y);
    Vfpu_Mat4Mul(matrix, matrix, &r);
    *out = *matrix;
}

void Mat4_RotateLocalZYX(Mat4 *out, Mat4 *matrix, float x, float y, float z)
{
    Mat4 r;
    Vfpu_Mat4Identity(&r);
    sceVfpuMatrix4RotZ(&r, &r, z);
    sceVfpuMatrix4RotY(&r, &r, y);
    sceVfpuMatrix4RotX(&r, &r, x);
    Vfpu_Mat4Mul(matrix, matrix, &r);
    *out = *matrix;
}

Mat4 *Mat4_ScaleRow0(Mat4 *matrix, Vec4A *vec4A, float x0)
{
    matrix->m[0] = (vec4A->x * x0);
    matrix->m[1] = (vec4A->y * x0);
    matrix->m[2] = (vec4A->z * x0);
    matrix->m[3] = (vec4A->w * x0);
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

Mat4 *Mat4_ScaleRow1(Mat4 *matrix, const void *p1Arg, float x0)
{
    ScaleRow1View *p1 = (ScaleRow1View *)p1Arg;
    matrix->m[4] = (p1->m10 * x0);
    matrix->m[5] = (p1->m11 * x0);
    matrix->m[6] = (p1->m12 * x0);
    matrix->m[7] = (p1->m13 * x0);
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

Mat4 *Mat4_ScaleRow2(Mat4 *matrix, const void *p1Arg, float x0)
{
    ScaleRow2View *p1 = (ScaleRow2View *)p1Arg;
    matrix->m[8] = (p1->m20 * x0);
    matrix->m[9] = (p1->m21 * x0);
    matrix->m[10] = (p1->m22 * x0);
    matrix->m[11] = (p1->m23 * x0);
    return matrix;
}

void Mat4_RotateY(Mat4 *matrix, float arg1)
{
    sceVfpuMatrix4RotY(matrix, matrix, arg1);
}
