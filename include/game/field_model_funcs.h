#ifndef GAME_FIELD_MODEL_FUNCS_H
#define GAME_FIELD_MODEL_FUNCS_H

struct FieldModel;

extern "C" {
int FieldModel_AcquireInstance(int *param_1);
void FieldModel_Delete(FieldModel *fieldModel);
void *FieldModel_NewInstance(int **arg0);
void FieldModel_PlayAnim(int *param_1, int param_2, int param_3);
void FieldModel_ReleaseInstance(void *o, void *p);
void FieldModel_SetPaletteAnim(FieldModel *fieldModel, int id, int r, int g, int b, int a, float t);
}

#endif
