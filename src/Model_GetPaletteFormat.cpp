#include "game/model.h"
#include "game/model_funcs.h"
#include "game/palette_funcs.h"

struct E24 {
    int a, b, c;
    void *palette;
    int d, e;
};

int Model_GetPaletteFormat(Model *o, int i)
{
    int r = -1;
    E24 *e = (E24 *)Model_GetTextureAt(o, i);
    if (e)
        r = Palette_GetFormat((Palette *)e->palette);
    return r;
}
