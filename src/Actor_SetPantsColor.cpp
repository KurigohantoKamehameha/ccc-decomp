#include "game/actor_funcs.h"
#include "game/texture.h"
#include "game/types.h"
#include "game/model_funcs.h"
#include "game/palette_funcs.h"

extern "C" {
extern char s_pants[1];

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
    texture = (Texture *)Model_GetTexture(model, index);
    if (!texture || !texture->palette)
        return;
    kind = Model_GetPaletteKind(model, index);
    format = Model_GetPaletteFormat(model, index);
    for (i = 0; i < count; ++i)
        Palette_SetColor(kind, format, texture->palette->colors, i, colors[i].r, colors[i].g, colors[i].b, colors[i].a);
}
}
