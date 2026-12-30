#ifndef GAME_VFPU_FUNCS_H
#define GAME_VFPU_FUNCS_H

typedef struct Mat4 Mat4;
typedef struct Mat44A Mat44A;
typedef struct Mat4A Mat4A;
typedef struct Pos2 Pos2;
typedef struct Vec2 Vec2;
typedef struct Vec2A Vec2A;
typedef struct Vec2WA Vec2WA;
typedef struct Vec3 Vec3;
typedef struct Vec4 Vec4;
typedef struct Vec4A Vec4A;

#ifdef __cplusplus
#include "game/vec_copy.h"
typedef Pos2W Vec2Result;
#else
typedef Vec2WA Vec2Result;
#endif
#ifdef __cplusplus
extern "C" {
#endif
float Vfpu_Cosf(float);
float Vfpu_Fabsf(float);
void Vfpu_Mat2Identity(void *);
void Vfpu_Mat2TransformVec2(Vec2 *, const void *, const Vec2 *);
void Vfpu_Mat4Copy(Mat44A *, const Mat44A *);
float Vfpu_Mat4Determinant(const void *m);
void *Vfpu_Mat4Identity(void *);
void Vfpu_Mat4InverseRigid(Mat4A *, Mat4A *);
void Vfpu_Mat4LookAt(void *, const void *, const void *, const void *);
void *Vfpu_Mat4Mul(void *, const void *, const void *);
void Vfpu_Mat4Orthonormalize(Mat44A *, const Mat44A *);
void Vfpu_Mat4Scale(void *, void *, float);
void Vfpu_Mat4TransformVec4(void *, const void *, const void *);
void *Vfpu_Mat4Translate(void *, const void *, const void *);
void Vfpu_QuatConjugate(Vec4 *, Vec4 *);
void Vfpu_QuatFromAxisAngle(Vec4 *, void *, float);
void Vfpu_QuatMul(Vec4 *, Vec4 *, Vec4 *);
void Vfpu_QuatToMat4(Mat4 *, Vec4 *);
float Vfpu_Sinf(float);
float Vfpu_Sqrtf(float value);
float Vfpu_Tanf(float);
Vec2Result Vfpu_Vec2Add(const void *, const void *);
void Vfpu_Vec2Lerp(Vec3 *, void *, void *, float);
void Vfpu_Vec2Normalize(Vec2WA *, const Vec2WA *);
Vec2Result Vfpu_Vec2Scale(const void *, float);
Vec2Result Vfpu_Vec2Sub(const void *, const void *);
void Vfpu_Vec3Add(void *out, const void *a, const void *b);
void Vfpu_Vec3Copy(Vec3 *, const Vec3 *);
void Vfpu_Vec3Cross(void *, const void *, const void *);
float Vfpu_Vec3Dot(const void *, const void *);
void Vfpu_Vec3Lerp(Vec3 *, Vec3 *, Vec3 *, float);
void Vfpu_Vec3Mul(Vec3 *, const Vec3 *, const Vec3 *);
void Vfpu_Vec3Normalize(void *out, const void *v);
void Vfpu_Vec3Scale(void *out, const void *v, float scale);
void Vfpu_Vec3Set(void *, float, float, float);
void Vfpu_Vec3Sub(void *out, const void *a, const void *b);
void Vfpu_Vec4Cross(Vec4A *, Vec4A *, Vec4A *);
void Vfpu_Vec4Normalize(Vec4 *, Vec4 *);
void Vfpu_Vec4Normalize3(Vec4A *, const Vec4A *);
void Vfpu_Vec4Scale(Vec4A *, const Vec4A *, float);
Vec4A *Vfpu_Vec4Set(Vec4A *, float, float, float, float);
void Vfpu_Vec4Sub(Vec4A *, Vec4A *, Vec4A *);
void sceVfpuMatrix2RotZ(void *, const void *, float);
void sceVfpuMatrix4Inverse2(Mat4 *, float *, Mat4 *);
void sceVfpuMatrix4Rot(void *, const void *, const void *);
void *sceVfpuMatrix4RotX(void *, const void *, float);
void *sceVfpuMatrix4RotY(void *, const void *, float);
void sceVfpuMatrix4RotZ(void *, const void *, float);
void sceVfpuMemcpy(unsigned int *, const unsigned int *, int);
unsigned char *sceVfpuMemset(unsigned char *, int, int);
void sceVfpuOrthoMatrix(void *, float, float, float, float, float, float);
void sceVfpuPerspectiveMatrix(float *, float, float, float, float);
void sceVfpuQuaternionFromMatrix(void *, Mat4A *);
float sceVfpuScalarAcos(float);
float sceVfpuScalarAtan(float);
float sceVfpuScalarAtan2(float, float);
void sceVfpuVector3Hermite(void *, void *, void *, void *, void *, float);
#ifdef __cplusplus
}
#endif

#endif
