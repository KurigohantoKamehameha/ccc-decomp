#ifndef GAME_FIELD_MODEL_FUNCS_H
#define GAME_FIELD_MODEL_FUNCS_H

#include "game/ref.h"

typedef struct FieldModel FieldModel;
typedef struct Model Model;

#ifdef __cplusplus
extern "C" {
#endif
Model *FieldModel_AcquireInstance(FieldModel *fieldModel);
void FieldModel_Delete(FieldModel *fieldModel);
char *FieldModel_New(char *name, int instanceCount, short loadFlags, unsigned int modelFlags, float scale);
void *FieldModel_NewInstance(REF(int) *fieldModel);
void FieldModel_PlayAnim(int *fieldModel, int modelIndex, int motionIndex);
void FieldModel_ReleaseInstance(FieldModel *fieldModel, Model *instance);
void FieldModel_SetLoop(FieldModel *model, int loop);
void FieldModel_SetPaletteAnim(FieldModel *fieldModel, int texId, int row, int start, int backwards, int count, float speed);
#ifdef __cplusplus
}
#endif

#endif
