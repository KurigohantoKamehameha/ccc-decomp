#include "game/bg_field_model.h"
#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/model_funcs.h"

extern "C" {
void PaletteAnim_SetParams(void *, float, unsigned char, unsigned char, unsigned char, unsigned char);
void PaletteAnim_SetTexture(void *, int);

void BgField_StartPaletteAnim(BgField *bgField, int i, int id, int r, int g, int b, int a, float t)
{
    int k = Model_FindTexture(((char *)&((BgFieldModel *)bgField->models)[i].model), id);
    if (k == 0)
        return;
    PaletteAnim_SetParams(&((BgFieldModel *)bgField->models)[i].paletteAnim, t, r, g, b, a);
    PaletteAnim_SetTexture(&((BgFieldModel *)bgField->models)[i].paletteAnim, k);
    Model_SetFlags((Model *)((char *)&((BgFieldModel *)bgField->models)[i].model), 0x1000);
}
}
