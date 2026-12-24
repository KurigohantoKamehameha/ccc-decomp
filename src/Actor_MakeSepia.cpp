#include "game/actor_funcs.h"
#include "game/tex_ref.h"
#include "game/texture.h"

extern "C" {
extern int Model_GetTextureCount(Model *);
extern void Model_MakePaletteSepia(Model *, int);
extern int Palette_GetKind(Palette *), Palette_GetFormat(Palette *);
extern void Palette_ToSepia(int, int, void *);

void Actor_MakeSepia(Actor *actor)
{
    Model *model = &actor->model;
    int count = Model_GetTextureCount(model);
    int i = 0;
    for (; i < count; ++i)
        Model_MakePaletteSepia(model, i);

    ActorTextures *set = (ActorTextures *)actor->textureSet;
    if (set) {
        int j;
        int count = set->count;
        for (j = 0; j < count; ++j) {
            Texture *texture = (Texture *)(((TexRef *)((ActorTextures *)actor->textureSet)->textures)[j].texture);
            if (texture && texture->palette) {
                Palette *palette = texture->palette;
                int kind = Palette_GetKind(palette);
                int format = Palette_GetFormat(texture->palette);
                Palette_ToSepia(kind, format, texture->palette->colors);
            }
        }
    }
}
}
