#include "game/actor_funcs.h"
#include "game/texture.h"
#include "game/types.h"

extern "C" {
extern char s_pants[1];
extern int Model_FindTextureIndexLike(Model *, const char *);
extern Texture *Model_GetTexture(Model *, int);
extern int Model_GetPaletteKind(Model *, int);
extern int Model_GetPaletteFormat(Model *, int);
extern void Palette_SetColor(int, int, void *, int, int, int, int, int);

void Actor_SetPantsColor(Actor *actor, const Rgba *colors, int count)
{
    Model *model;
    Texture *texture;
    int index, kind, format, i;

    if (!colors)
        return;
    model = &actor->model;
    index = Model_FindTextureIndexLike(model, s_pants);
    if (index < 0)
        return;
    texture = Model_GetTexture(model, index);
    if (!texture || !texture->palette)
        return;
    kind = Model_GetPaletteKind(model, index);
    format = Model_GetPaletteFormat(model, index);
    for (i = 0; i < count; ++i)
        Palette_SetColor(kind, format, texture->palette->colors, i, colors[i].r, colors[i].g, colors[i].b, colors[i].a);
}
}
