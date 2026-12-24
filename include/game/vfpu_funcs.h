#ifndef GAME_VFPU_FUNCS_H
#define GAME_VFPU_FUNCS_H

struct Mat4;
struct Mat44A;
struct Mat4A;
struct Pos2;
struct Vec2;
struct Vec2A;
struct Vec2WA;
struct Vec3;
struct Vec4;
struct Vec4A;

extern "C" {
float Vfpu_Cosf(float);
float Vfpu_Fabsf(float);
void Vfpu_Mat2Identity(void *);
void Vfpu_Mat2TransformVec2(Vec2 *, const void *, const Vec2 *);
void Vfpu_Mat4Copy(Mat44A *, const Mat44A *);
int Vfpu_Mat4Determinant(int, int, int, int);
void Vfpu_Mat4Identity(void *);
void Vfpu_Mat4InverseRigid(Mat4A *, Mat4A *);
void Vfpu_Mat4LookAt(void *, const void *, const void *, const void *);
void Vfpu_Mat4Mul(void *, const void *, const void *);
void Vfpu_Mat4Orthonormalize(Mat44A *, const Mat44A *);
void Vfpu_Mat4Scale(void *, void *, float);
void Vfpu_Mat4TransformVec4(void *, const void *, const void *);
void Vfpu_Mat4Translate(void *, const void *, const void *);
void Vfpu_QuatConjugate(Vec4 *, Vec4 *);
void Vfpu_QuatFromAxisAngle(Vec4 *, void *, float);
void Vfpu_QuatMul(Vec4 *, Vec4 *, Vec4 *);
void Vfpu_QuatToMat4(Mat4 *, Vec4 *);
float Vfpu_Sinf(float);
float Vfpu_Sqrtf(float value);
float Vfpu_Tanf(float);
Pos2 *Vfpu_Vec2Add(const void *, const void *);
void Vfpu_Vec2Lerp(Vec3 *, void *, void *, float);
void Vfpu_Vec2Normalize(Vec2WA *, const Vec2WA *);
Vec2A *Vfpu_Vec2Scale(const void *, const Vec2A *);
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
void sceVfpuMatrix2RotZ(void *, const void *, void *);
void sceVfpuMatrix4Inverse2(Mat4 *, float *, Mat4 *);
void sceVfpuMatrix4Rot(void *, const void *, const void *);
void sceVfpuMatrix4RotX(void *, const void *, void *);
void sceVfpuMatrix4RotY(void *, const void *, void *);
void sceVfpuMatrix4RotZ(void *, const void *, void *);
void sceVfpuMemcpy(unsigned int *, const unsigned int *, int);
unsigned char *sceVfpuMemset(unsigned char *, int, int);
void sceVfpuOrthoMatrix(void *, float, float, float, float, float, float);
void sceVfpuPerspectiveMatrix(float *, float, float, float, float);
void sceVfpuQuaternionFromMatrix(void *, Mat4A *);
float sceVfpuScalarAcos(float);
float sceVfpuScalarAtan(float);
float sceVfpuScalarAtan2(float, float);
void sceVfpuVector3Hermite(void *, void *, void *, void *, void *, float);
}

#endif
