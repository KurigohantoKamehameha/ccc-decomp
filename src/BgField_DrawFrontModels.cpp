#include "game/bg_field_model.h"
#include "game/bg_field.h"

extern "C" {
void PaletteAnim_Apply(void *);
void Model_DrawLists(void *);
void PaletteAnim_Restore(void *);

void BgField_DrawFrontModels(BgField *s)
{
    BgFieldModel **it = (BgFieldModel **)s->frontModels;
    BgFieldModel **end = (BgFieldModel **)s->frontModelsEnd;
    while (it != end) {
        BgFieldModel **next = it + 1;
        if (!((*it)->flags & 1) || (*it)->flags & 0x20) {
            it = next;
            continue;
        }
        PaletteAnim_Apply((*it)->paletteAnim);
        Model_DrawLists(&(*it)->model);
        PaletteAnim_Restore((*it)->paletteAnim);
        it = next;
    }
}
}
