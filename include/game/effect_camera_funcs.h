#ifndef GAME_EFFECT_CAMERA_FUNCS_H
#define GAME_EFFECT_CAMERA_FUNCS_H

typedef struct Mat4 Mat4;
typedef struct Mat44 Mat44;
typedef struct Vec3 Vec3;
typedef struct Vec4 Vec4;

#ifdef __cplusplus
extern "C" {
#endif
Mat44 *EffectCamera_GetBasis(Mat44 *out);
Vec3 *EffectCamera_GetEye(Vec3 *out);
float EffectCamera_GetFov(void);
float EffectCamera_GetNear(void);
Mat4 *EffectCamera_GetProjection(Mat4 *out);
Vec3 *EffectCamera_GetTarget(Vec3 *out);
Vec4 *EffectCamera_GetViewport(Vec4 *out);
void *EffectCamera_GetView(void *out);
float EffectCamera_LoadFar(float *out);
float EffectCamera_LoadNear(float *out);
Vec3 *EffectCamera_ProjectPoint(Vec3 *out, Vec3 *in);
#ifdef __cplusplus
}
#endif

#endif
