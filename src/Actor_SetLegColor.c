#include "game/actor.h"
#include "game/texture.h"
#include "game/types.h"

extern char s_leg[1];
extern int Model_FindTextureIndexLike(Model *, const char *);
extern Texture *Model_GetTexture(Model *, int);
extern int Model_GetPaletteKind(Model *, int);
extern int Model_GetPaletteFormat(Model *, int);
extern void Palette_SetColor(int, int, void *, int, int, int, int, int);
extern int Actor_GetFemaleCostumePart1(Actor *);

void Actor_SetLegColor(Actor *actor, const Color *colors, int count)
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
    texture = Model_GetTexture(model, index);
    if (!texture || !texture->palette)
        return;
    kind = Model_GetPaletteKind(model, index);
    format = Model_GetPaletteFormat(model, index);
    switch (Actor_GetFemaleCostumePart1(actor)) {
    case 0:
        {
            int n;
            for (n = 0; n < count; ++n)
                Palette_SetColor(kind, format, texture->palette->colors, n, colors[n].r, colors[n].g, colors[n].b, colors[n].a);
        }
        break;
    case 1:
        {
            int n;
            for (n = 0; n < count; ++n)
                Palette_SetColor(kind, format, texture->palette->colors, n, colors[n].r, colors[n].g, colors[n].b, colors[n].a);
        }
        break;
    case 2:
        break;
    case 3:
        {
            int n;
            for (n = 0; n < 5; ++n)
                Palette_SetColor(kind, format, texture->palette->colors, n, colors[n].r, colors[n].g, colors[n].b, colors[n].a);
        }
        break;
    case 4:
        {
            int n;
            for (n = 0; n < 10; ++n)
                Palette_SetColor(kind, format, texture->palette->colors, n, colors[n].r, colors[n].g, colors[n].b, colors[n].a);
        }
        break;
    }
}
