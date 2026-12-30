#ifndef GAME_MAT4_FUNCS_H
#define GAME_MAT4_FUNCS_H

typedef struct Mat4 Mat4;
typedef struct Mat44 Mat44;
typedef struct Mat4A Mat4A;
typedef struct Vec4 Vec4;

typedef struct Vec4A Vec4A;

#ifdef __cplusplus
extern "C" {
#endif
float Mat4_Determinant(Mat4 *m);
Mat4 *Mat4_FromAxisAngle(Mat4 *out, const void *unused, Vec4 *q, float angle);
float Mat4_GetPitch(const Mat4 *matrix);
float Mat4_GetRoll(void *matrix);
float Mat4_GetYaw(void *matrixArg);
void Mat4_Identity(Mat4 *a);
void Mat4_InitGlobalIdentity(void);
Mat4 Mat4_Inverse(Mat4 *m);
void Mat4_InverseTransform(Mat44 *dst, const Mat44 *src);
int Mat4_NormalizeAxes(Mat4 *a0);
void Mat4_RotateLocalXYZ(Mat4 *out, Mat4 *b, float x, float y, float z);
void Mat4_RotateLocalXZY(Mat4 *out, Mat4 *b, float x, float y, float z);
void Mat4_RotateLocalYXZ(Mat4 *out, Mat4 *b, float x, float y, float z);
void Mat4_RotateLocalYZX(Mat4 *out, Mat4 *b, float x, float y, float z);
void Mat4_RotateLocalZXY(Mat4 *out, Mat4 *b, float x, float y, float z);
void Mat4_RotateLocalZYX(Mat4 *out, Mat4 *b, float x, float y, float z);
void Mat4_RotateY(Mat4 *p0, float angle);
Mat4 *Mat4_RotateYXZ(Mat4 *out, Mat4 *in, float x, float y, float z);
Mat4 *Mat4_ScaleRow0(Mat4 *p0, Vec4A *source, float scale);
Mat4 *Mat4_ScaleRow1(Mat4 *p0, const void *source, float scale);
Mat4 *Mat4_ScaleRow2(Mat4 *p0, const void *source, float scale);
float *Mat4_Set(Mat4A *matrixArg, float a, float b, float c, float d, float e, float f, float g, float h, float i, float j, float k, float l, float n, float o, float p, float q);
void Mat4_SetScale(float *m, float x, float y, float z);
float *Mat4_TransformDir(float *out, const float *in, const float *matrix);
float *Mat4_TransformPoint(float *out, const float *in, const float *matrix);
#ifdef __cplusplus
}
#endif

#endif
