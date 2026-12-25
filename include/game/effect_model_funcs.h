#ifndef GAME_EFFECT_MODEL_FUNCS_H
#define GAME_EFFECT_MODEL_FUNCS_H

typedef struct EffectModel EffectModel;
typedef struct Mat44A Mat44A;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
int EffectModel_AddMotion(EffectModel *effectModel, void *data, int unused, int *out);
void EffectModel_ClearVisible(EffectModel *effectModel);
EffectModel *EffectModel_Clone(EffectModel *src);
void EffectModel_Delete(EffectModel *effectModel);
void EffectModel_Draw(EffectModel *effectModel);
EffectModel *EffectModel_New(EffectModel *effectModel, void *data, int size, unsigned char tagged);
void EffectModel_Prepare(EffectModel *effectModel);
void EffectModel_SetAlpha(EffectModel *effectModel, float v);
void EffectModel_SetColor(EffectModel *effectModel, int v);
void EffectModel_SetFlag(EffectModel *effectModel, unsigned char v);
void EffectModel_SetPosition(EffectModel *effectModel, Vec3 *p1);
void EffectModel_SetRotation(EffectModel *effectModel, Mat44A *p1);
void EffectModel_SetScale(EffectModel *effectModel, float x, float y, float z);
void EffectModel_SetSpeed(EffectModel *effectModel, float speed, int unused);
void EffectModel_SetVisible(EffectModel *effectModel, unsigned char x);
void EffectModel_StartMotion(EffectModel *effectModel, int arg1);
void EffectModel_UpdateMatrix(EffectModel *effectModel);
#ifdef __cplusplus
bool EffectModel_AddTexAnim(EffectModel *effectModel, int id, int unused, int *out, bool hi);
}
#endif

#endif
