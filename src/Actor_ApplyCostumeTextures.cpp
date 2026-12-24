#include "game/actor_funcs.h"
#include "game/costume.h"

extern "C" {
extern const char s_leg[1], s_pants[1], s_glass[1], s_ankle[1], s_hand[1];
void Model_ReplaceTexture(Model *, const char *, void *);
Texture *Model_FindTextureLike(Model *, const char *);
void CostumePalettes_Copy(CostumePalettes *, Palette *, Palette *, Palette *);

inline Palette *GetPalette(Texture *texture)
{
    return texture ? texture->palette : 0;
}

void Actor_ApplyCostumeTextures(Actor *actor)
{
    int ankle = actor->costumeTextures.current, second = actor->costumeTextures.part1;
    int pants = actor->costumeTextures.part2, mode = (int)actor->costumeTextures.mode;
#define TEXTURES ((CostumeTextures *)actor->costumeTextures.textures)
    switch (mode) {
    case 0:
        if (TEXTURES) {
            if (ankle >= 0)
                Model_ReplaceTexture(&actor->model, s_ankle, &TEXTURES->ankle[ankle]);
            if (second >= 0)
                Model_ReplaceTexture(&actor->model, s_leg, &TEXTURES->part1[second]);
            if (pants >= 0)
                Model_ReplaceTexture(&actor->model, s_pants, &TEXTURES->part2[pants]);
            Texture *glass = Model_FindTextureLike(&actor->model, s_glass);
            Texture *leg = Model_FindTextureLike(&actor->model, s_leg);
            Texture *pantsTexture = Model_FindTextureLike(&actor->model, s_pants);
            if (actor->costumePack)
                CostumePalettes_Copy(actor->costumePack, GetPalette(glass), GetPalette(leg), GetPalette(pantsTexture));
        }
        break;
    case 1:
        if (TEXTURES) {
            if (ankle >= 0)
                Model_ReplaceTexture(&actor->model, s_ankle, &TEXTURES->ankle[ankle]);
            if (second >= 0)
                Model_ReplaceTexture(&actor->model, s_hand, &TEXTURES->part1[second]);
            Palette *none = 0;
            Texture *glass = Model_FindTextureLike(&actor->model, s_glass);
            Texture *hand = Model_FindTextureLike(&actor->model, s_hand);
            if (actor->costumePack)
                CostumePalettes_Copy(actor->costumePack, GetPalette(glass), GetPalette(hand), none);
        }
        break;
    }
}
}
