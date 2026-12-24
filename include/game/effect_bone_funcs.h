#ifndef GAME_EFFECT_BONE_FUNCS_H
#define GAME_EFFECT_BONE_FUNCS_H

typedef struct BoneModel BoneModel;
typedef struct Mat4 Mat4;
typedef struct Target Target;

#ifdef __cplusplus
extern "C" {
#endif
int EffectBone_Follow(void *target);
int EffectBone_FollowActor(BoneModel *model);
void EffectBone_GetMatrix(Mat4 *out, BoneModel *model);
void EffectBone_GetTranslation(Mat4 *out, BoneModel *model);
int EffectBone_MoveParticles(void *o);
int EffectBone_Place(Target *target);
#ifdef __cplusplus
}
#endif

#endif
