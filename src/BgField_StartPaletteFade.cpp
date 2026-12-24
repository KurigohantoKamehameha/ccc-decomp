#include "game/bg_field.h"
#include "game/bg_field_model.h"
#include "game/model_data.h"

extern "C" {
void PaletteList_CopyFromTextures(BgFieldPalette *, int, int, int);

void BgField_StartPaletteFade(BgField *bgField, int a, int b, int c)
{
    int i;
    for (i = 0; i < 5; i++) {
        BgFieldModel *e = &((BgFieldModel *)bgField->models)[i];
        if (e && (e->flags & 1)) {
            ModelData *m = (ModelData *)e->model.data;
            int x = (int)e->model.textures;
            if (m == 0 || x == 0)
                continue;
            PaletteList_CopyFromTextures(&bgField->palettes[i], x, m->textureCount, 0);
        }
    }
    bgField->paletteFrom = a;
    bgField->paletteTo = b;
    bgField->paletteDuration = c;
    bgField->paletteFadeActive = 1;
}
}
