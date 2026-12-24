#include "game/palette.h"
#include "game/texture.h"
extern "C" int Model_GetTextureCount(void *);
extern "C" Texture *Model_GetTexture(void *, int);
extern "C" int Model_GetPaletteKind(void *, int);
extern "C" int Model_GetPaletteFormat(void *, int);
extern "C" void Palette_ToSepia(int, int, int);

extern "C" void Model_MakePaletteSepia(void *m, int i)
{
    int n = Model_GetTextureCount(m);
    if (i >= 0 && i < n) {
        Texture *e = Model_GetTexture(m, i);
        if (e && ((Palette *)e->palette)) {
            int a = Model_GetPaletteKind(m, i);
            Palette_ToSepia(a, Model_GetPaletteFormat(m, i), (*(int *)&((Palette *)e->palette)->colors));
        }
    }
}
