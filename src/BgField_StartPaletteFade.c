#include "game/bg_field.h"
#include "game/bg_field_model.h"
typedef struct M { int pad[2]; int textureCount; } M;



void PaletteList_CopyFromTextures(BgFieldPalette *, int, int, int);
void BgField_StartPaletteFade(BgField *o, int a, int b, int c)
{
    int i;
    for (i = 0; i < 5; i++) {
        BgFieldModel *e = &((BgFieldModel *)o->models)[i];
        if (e && (e->flags & 1)) {
            M *m = e->model.data;
            int x = e->model.textures;
            if (m == 0 || x == 0) continue;
            PaletteList_CopyFromTextures(&o->palettes[i], x, m->textureCount, 0);
        }
    }
    o->paletteFrom = a;
    o->paletteTo = b;
    o->paletteDuration = c;
    o->paletteFadeActive = 1;
}
