#include "game/bg_field_model.h"
#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/model_funcs.h"
#include "game/palette_anim_funcs.h"

extern "C" {
void BgField_DrawModels(BgField *bgField)
{
    BgFieldModel **it;
    BgFieldModel **end;
    BgField_ApplyFog(bgField);
    it = (BgFieldModel **)bgField->mainModels;
    end = (BgFieldModel **)bgField->mainModelsEnd;
    while (it != end) {
        BgFieldModel **next = it + 1;
        if (!((*it)->flags & 1) || (*it)->flags & 0x20) {
            it = next;
            continue;
        }
        PaletteAnim_Apply((PaletteAnim *)((*it)->paletteAnim));
        Model_Draw(&(*it)->model);
        PaletteAnim_Restore((PaletteAnim *)((*it)->paletteAnim));
        it = next;
    }
}
}
