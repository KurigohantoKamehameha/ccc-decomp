#ifndef GAME_EFFECT_CAMERA_FUNCS_H
#define GAME_EFFECT_CAMERA_FUNCS_H

struct Mat4;
struct Mat44;
struct Vec3;
struct Vec4;

extern "C" {
Mat44 *EffectCamera_GetBasis(Mat44 *a0);
Vec3 *EffectCamera_GetEye(Vec3 *out);
float EffectCamera_GetFov(void);
float EffectCamera_GetNear(void);
Mat4 *EffectCamera_GetProjection(Mat4 *out);
Vec3 *EffectCamera_GetTarget(Vec3 *out);
Vec4 *EffectCamera_GetVec2B0(Vec4 *out);
void *EffectCamera_GetView(void *p0);
float EffectCamera_LoadFar(float *p0);
float EffectCamera_LoadNear(float *p0);
Vec3 *EffectCamera_ProjectPoint(Vec3 *out, Vec3 *in);
}

#endif
