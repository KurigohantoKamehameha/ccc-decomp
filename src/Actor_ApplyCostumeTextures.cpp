#include "game/actor.h"

struct TextureInfo { char pad0[0xC]; int palette; };
struct TextureEntry { int w[6]; };
struct CostumeTextures { TextureEntry accessory[5], second[5], pants[5]; };

extern "C" {
extern const char s_leg[1], s_pants[1], s_glass[1], s_ankle[1], s_hand[1];
void Model_ReplaceTexture(Model *, const char *, void *);
TextureInfo *Model_FindTextureLike(Model *, const char *);
void CostumePalettes_Copy(void *, int, int, int);

inline int GetPalette(TextureInfo *texture) { return texture ? texture->palette : 0; }

void Actor_ApplyCostumeTextures(Actor *actor)
{
    int ankle = actor->costumeTextures.current, second = actor->costumeTextures.part1;
    int pants = actor->costumeTextures.part2, mode = (int)actor->costumeTextures.mode;
#define TEXTURES ((CostumeTextures *)actor->costumeTextures.textures)
    switch (mode) {
    case 0:
        if (TEXTURES) {
            if (ankle >= 0)
                Model_ReplaceTexture(&actor->model, s_ankle, &TEXTURES->accessory[ankle]);
            if (second >= 0)
                Model_ReplaceTexture(&actor->model, s_leg, &TEXTURES->second[second]);
            if (pants >= 0)
                Model_ReplaceTexture(&actor->model, s_pants, &TEXTURES->pants[pants]);
            TextureInfo *glass = Model_FindTextureLike(&actor->model, s_glass);
            TextureInfo *leg = Model_FindTextureLike(&actor->model, s_leg);
            TextureInfo *pantsTexture = Model_FindTextureLike(&actor->model, s_pants);
            if (actor->costumePack)
                CostumePalettes_Copy(actor->costumePack, GetPalette(glass), GetPalette(leg), GetPalette(pantsTexture));
        }
        break;
    case 1:
        if (TEXTURES) {
            if (ankle >= 0)
                Model_ReplaceTexture(&actor->model, s_ankle, &TEXTURES->accessory[ankle]);
            if (second >= 0)
                Model_ReplaceTexture(&actor->model, s_hand, &TEXTURES->second[second]);
            int none = 0;
            TextureInfo *glass = Model_FindTextureLike(&actor->model, s_glass);
            TextureInfo *hand = Model_FindTextureLike(&actor->model, s_hand);
            if (actor->costumePack)
                CostumePalettes_Copy(actor->costumePack, GetPalette(glass), GetPalette(hand), none);
        }
        break;
    }
}
}
