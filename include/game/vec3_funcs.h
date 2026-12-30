#ifndef GAME_VEC3_FUNCS_H
#define GAME_VEC3_FUNCS_H

typedef struct Mat4 Mat4;
typedef struct Vec3 Vec3;
typedef struct Vec3W Vec3W;
typedef struct Vec3WA Vec3WA;

#ifdef __cplusplus
extern "C" {
#endif
void Vec3_Add(const void *first, Vec3 *out, void *second);
Vec3W *Vec3_AddTo(Vec3W *a, Vec3W *b);
void *Vec3_Copy(Vec3 *to, Vec3 *from);
void *Vec3_CopyIfSet(void *dst, const void *src);
float Vec3_Distance(Vec3 *a, Vec3 *b);
float Vec3_DistanceSq(Vec3 *a, Vec3 *b);
void Vec3_GetNormalizedXZ(void *outArg, const void *inArg);
float Vec3_GetPitch(Vec3 *v);
float Vec3_GetYaw(Vec3 *v);
float Vec3_LengthSq(Vec3 *p0);
void Vec3_Normalize(const void *vec, Vec3 *out);
void Vec3_NormalizeXZ(const Vec3 *vector, Vec3 *out);
float Vec3_PitchDiff(Vec3WA *a, Vec3WA *b);
void Vec3_RotateAxis(Vec3W *out, Vec3W *v, Vec3W *axis, float angle);
void Vec3_RotateX(Vec3 *o, Vec3 *v, float angle);
void Vec3_RotateY(Vec3 *o, Vec3 *v, float angle);
void Vec3_Scale(const void *vec, Vec3 *out, float factor);
Vec3 *Vec3_Set(Vec3 *v, float x, float y, float z);
void Vec3_Sub(const void *first, Vec3 *out, void *second);
Vec3 *Vec3_Transform(Vec3 *o, Mat4 *m, Vec3 *v);
float Vec3_YawDiff(const void *from, const void *to);
#ifdef __cplusplus
}
#endif

#endif
