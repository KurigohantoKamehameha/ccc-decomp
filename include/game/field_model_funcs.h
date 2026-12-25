#ifndef GAME_FIELD_MODEL_FUNCS_H
#define GAME_FIELD_MODEL_FUNCS_H

typedef struct FieldModel FieldModel;
typedef struct Model Model;

#ifdef __cplusplus
extern "C" {
#endif
Model *FieldModel_AcquireInstance(FieldModel *fieldModel);
void FieldModel_Delete(FieldModel *fieldModel);
char *FieldModel_New(char *name, int n, short flags, unsigned int fl, float f);
void *FieldModel_NewInstance(int **arg0);
void FieldModel_PlayAnim(int *param_1, int param_2, int param_3);
void FieldModel_ReleaseInstance(FieldModel *fieldModel, Model *instance);
void FieldModel_SetLoop(FieldModel *model, int loop);
void FieldModel_SetPaletteAnim(FieldModel *fieldModel, int id, int r, int g, int b, int a, float t);
#ifdef __cplusplus
}
#endif

#endif
