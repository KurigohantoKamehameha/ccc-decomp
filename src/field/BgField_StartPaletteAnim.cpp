#include "game/bg_field_model.h"
#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/model_funcs.h"
#include "game/palette_anim_funcs.h"

extern "C" {
void BgField_StartPaletteAnim(BgField *bgField, int index, int texId, int r, int g, int b, int a, float speed)
{
    int texture = Model_FindTexture(((char *)&((BgFieldModel *)bgField->models)[index].model), texId);
    if (texture == 0)
        return;
    PaletteAnim_SetParams((&((BgFieldModel *)bgField->models)[index].paletteAnim), r, g, b, a, speed);
    PaletteAnim_SetTexture((&((BgFieldModel *)bgField->models)[index].paletteAnim), (Texture *)texture);
    Model_SetFlags((Model *)((char *)&((BgFieldModel *)bgField->models)[index].model), 0x1000);
}
}
