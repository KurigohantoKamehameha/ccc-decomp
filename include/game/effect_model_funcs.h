#ifndef GAME_EFFECT_MODEL_FUNCS_H
#define GAME_EFFECT_MODEL_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"

typedef struct EffectModel EffectModel;
typedef struct Mat44A Mat44A;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
int EffectModel_AddMotion(EffectModel *effectModel, void *data, int unused, int *out);
void EffectModel_ClearVisible(EffectModel *effectModel);
EffectModel *EffectModel_Clone(EffectModel *source);
void EffectModel_Delete(EffectModel *effectModel);
void EffectModel_Draw(EffectModel *effectModel);
EffectModel *EffectModel_New(EffectModel *effectModel, void *data, int size, int tagged);
void EffectModel_Prepare(EffectModel *effectModel);
void EffectModel_SetAlpha(EffectModel *effectModel, float alpha);
void EffectModel_SetColor(EffectModel *effectModel, int color);
void EffectModel_SetPaused(EffectModel *effectModel, unsigned char paused);
void EffectModel_SetScale(EffectModel *effectModel, Vec3 *scale);
void EffectModel_SetRotation(EffectModel *effectModel, Mat44A *rotation);
void EffectModel_SetPosition(EffectModel *effectModel, float x, float y, float z);
void EffectModel_SetSpeed(EffectModel *effectModel, int unused, float speed);
void EffectModel_SetVisible(EffectModel *effectModel, unsigned char visible);
void EffectModel_StartMotion(EffectModel *effectModel, int arg1);
void EffectModel_UpdateMatrix(EffectModel *effectModel);
#ifdef __cplusplus
bool EffectModel_AddTexAnim(EffectModel *effectModel, Addr id, int unused, int *out, int tagged);
}
#endif

#endif
