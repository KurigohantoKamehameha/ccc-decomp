#ifndef GAME_EFFECT_BONE_FUNCS_H
#define GAME_EFFECT_BONE_FUNCS_H

struct BoneModel;
struct Mat4;
struct Target;

extern "C" {
int EffectBone_Follow(void *target);
int EffectBone_FollowActor(BoneModel *model);
void EffectBone_GetMatrix(Mat4 *, BoneModel *);
void EffectBone_GetTranslation(Mat4 *out, BoneModel *model);
int EffectBone_MoveParticles(void *o);
int EffectBone_Place(Target *target);
}

#endif
