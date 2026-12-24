#include "game/actor_funcs.h"
#include "game/texture.h"
#include "game/types.h"
#include "game/model_funcs.h"
#include "game/palette_funcs.h"

extern "C" {
extern char s_leg[1];

void Actor_SetLegColor(Actor *actor, const Rgba *colors, int count)
{
    Model *model;
    Texture *texture;
    int index, kind, format, i;

    if (!colors)
        return;
    model = &actor->model;
    index = Model_FindTextureIndexLike(model, s_leg);
    if (index < 0)
        return;
    texture = (Texture *)Model_GetTexture(model, index);
    if (!texture || !texture->palette)
        return;
    kind = Model_GetPaletteKind(model, index);
    format = Model_GetPaletteFormat(model, index);
    switch (Actor_GetFemaleCostumePart1(actor)) {
    case 0: {
        int n;
        for (n = 0; n < count; ++n)
            Palette_SetColor(
                kind, format, texture->palette->colors, n, colors[n].r, colors[n].g, colors[n].b, colors[n].a);
    } break;
    case 1: {
        int n;
        for (n = 0; n < count; ++n)
            Palette_SetColor(
                kind, format, texture->palette->colors, n, colors[n].r, colors[n].g, colors[n].b, colors[n].a);
    } break;
    case 2:
        break;
    case 3: {
        int n;
        for (n = 0; n < 5; ++n)
            Palette_SetColor(
                kind, format, texture->palette->colors, n, colors[n].r, colors[n].g, colors[n].b, colors[n].a);
    } break;
    case 4: {
        int n;
        for (n = 0; n < 10; ++n)
            Palette_SetColor(
                kind, format, texture->palette->colors, n, colors[n].r, colors[n].g, colors[n].b, colors[n].a);
    } break;
    }
}
}
