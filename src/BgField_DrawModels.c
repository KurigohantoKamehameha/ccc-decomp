#include "game/bg_field_model.h"
#include "game/bg_field.h"


void BgField_ApplyFog(BgField *);
void PaletteAnim_Apply(void *);
void Model_Draw(void *);
void PaletteAnim_Restore(void *);

void BgField_DrawModels(BgField *s)
{
    BgFieldModel **it;
    BgFieldModel **end;
    BgField_ApplyFog(s);
    it = s->mainModels;
    end = s->mainModelsEnd;
    while (it != end) {
        BgFieldModel **next = it + 1;
        if (!((*it)->flags & 1) || (*it)->flags & 0x20) {
            it = next;
            continue;
        }
        PaletteAnim_Apply((*it)->paletteAnim);
        Model_Draw(&(*it)->model);
        PaletteAnim_Restore((*it)->paletteAnim);
        it = next;
    }
}
