#include "game/palette.h"
#include "game/texture.h"
#include "game/model_funcs.h"
#include "game/palette_funcs.h"

void Model_MakePaletteGray(Model *model, int i)
{
    int n = Model_GetTextureCount(model);
    if (i >= 0 && i < n) {
        Texture *e = (Texture *)Model_GetTexture(model, i);
        if (e && ((Palette *)e->palette)) {
            int a = Model_GetPaletteKind(model, i);
            Palette_ToGray((void *)a, (void *)Model_GetPaletteFormat(model, i), (*(int *)&((Palette *)e->palette)->colors));
        }
    }
}
