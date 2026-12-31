#ifndef GAME_EFFECT_BONE_FUNCS_H
#define GAME_EFFECT_BONE_FUNCS_H

#include "game/addr.h"

typedef struct BoneModel BoneModel;
typedef struct Mat4 Mat4;
typedef struct Target Target;

#ifdef __cplusplus
extern "C" {
#endif
int EffectBone_Follow(void *target);
int EffectBone_FollowActor(BoneModel *model);
void EffectBone_GetMatrix(Mat4 *out, BoneModel *model);
Mat4 EffectBone_GetTranslation(BoneModel *model);
int EffectBone_MoveParticles(void *effect);
int EffectBone_Place(Target *target);
#ifdef __cplusplus
}
#endif

#endif
