#include "game/field_model.h"
#include "game/field_model_funcs.h"
#include "game/model_funcs.h"
#include "game/palette_anim_funcs.h"

extern "C" {
typedef struct Mdl {
    char m[0x240];
} Mdl;

void FieldModel_SetPaletteAnim(FieldModel *fieldModel, int id, int r, int g, int b, int a, float t)
{
    int i;
    int k = Model_GetTexture((Model *)((Mdl *)fieldModel->models), id);
    if (k == 0)
        return;
    PaletteAnim_SetParams((&fieldModel->paletteAnim), r, g, b, a, t);
    PaletteAnim_SetTexture((&fieldModel->paletteAnim), (Texture *)k);
    for (i = 0; i < fieldModel->modelCount; i++)
        Model_SetFlags((Model *)(&((Mdl *)fieldModel->models)[i]), 0x1000);
}
}
