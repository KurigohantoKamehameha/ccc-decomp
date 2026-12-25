#include "game/field_model.h"
#include "game/field_model_funcs.h"
#include "game/model_funcs.h"
#include "game/palette_anim_funcs.h"

extern "C" {
typedef struct Mdl {
    char m[0x240];
} Mdl;

void FieldModel_SetPaletteAnim(FieldModel *fieldModel, int texId, int r, int g, int b, int a, float speed)
{
    int i;
    int texture = Model_GetTexture((Model *)((Mdl *)fieldModel->models), texId);
    if (texture == 0)
        return;
    PaletteAnim_SetParams(&fieldModel->paletteAnim, r, g, b, a, speed);
    PaletteAnim_SetTexture(&fieldModel->paletteAnim, (Texture *)texture);
    for (i = 0; i < fieldModel->modelCount; i++)
        Model_SetFlags((Model *)(&((Mdl *)fieldModel->models)[i]), 0x1000);
}
}
