#include "game/field_model.h"
#include "game/field_model_funcs.h"
#include "game/model_funcs.h"

extern "C" {
typedef struct Mdl {
    char m[0x240];
} Mdl;

void PaletteAnim_SetParams(void *, float, unsigned char, unsigned char, unsigned char, unsigned char);
void PaletteAnim_SetTexture(void *, int);

void FieldModel_SetPaletteAnim(FieldModel *fieldModel, int id, int r, int g, int b, int a, float t)
{
    int i;
    int k = Model_GetTexture((Model *)((Mdl *)fieldModel->models), id);
    if (k == 0)
        return;
    PaletteAnim_SetParams(&fieldModel->paletteAnim, t, r, g, b, a);
    PaletteAnim_SetTexture(&fieldModel->paletteAnim, k);
    for (i = 0; i < fieldModel->modelCount; i++)
        Model_SetFlags((Model *)(&((Mdl *)fieldModel->models)[i]), 0x1000);
}
}
