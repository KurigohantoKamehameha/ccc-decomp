#include "game/model.h"

struct E24 {
    int a, b, c;
    void *palette;
    int d, e;
};

extern "C" E24 *Model_GetTextureAt(Model *, int);
extern "C" int Palette_GetFormat(void *);

extern "C" int Model_GetPaletteFormat(Model *o, int i)
{
    int r = -1;
    E24 *e = Model_GetTextureAt(o, i);
    if (e)
        r = Palette_GetFormat(e->palette);
    return r;
}
