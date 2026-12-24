#include "game/bg_field.h"
#include "game/bg_field_model.h"
#include "game/model_data.h"
#include "game/bg_field_funcs.h"
#include "game/palette_list_funcs.h"

extern "C" {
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
            PaletteList_CopyFromTextures((PaletteList *)&bgField->palettes[i], (void *)x, m->textureCount, 0);
        }
    }
    bgField->paletteFrom = a;
    bgField->paletteTo = b;
    bgField->paletteDuration = c;
    bgField->paletteFadeActive = 1;
}
}
