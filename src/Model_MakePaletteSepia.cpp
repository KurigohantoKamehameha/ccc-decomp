#include "game/palette.h"
#include "game/texture.h"
struct Model;
extern "C" int Model_GetTextureCount(void *);
extern "C" Texture *Model_GetTexture(void *, int);
extern "C" int Model_GetPaletteKind(void *, int);
extern "C" int Model_GetPaletteFormat(void *, int);
extern "C" void Palette_ToSepia(int, int, int);

extern "C" void Model_MakePaletteSepia(Model *model, int i)
{
    int n = Model_GetTextureCount(model);
    if (i >= 0 && i < n) {
        Texture *e = Model_GetTexture(model, i);
        if (e && ((Palette *)e->palette)) {
            int a = Model_GetPaletteKind(model, i);
            Palette_ToSepia(a, Model_GetPaletteFormat(model, i), (*(int *)&((Palette *)e->palette)->colors));
        }
    }
}
