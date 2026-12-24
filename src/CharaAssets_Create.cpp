#include "game/funcs.h"
#include "game/character_assets.h"
extern "C" struct CharacterAssets *g_CharaAssets;
extern "C" void CharaAssets_Ctor(struct CharacterAssets *);

extern "C" bool CharaAssets_Create(void)
{
    if (!g_CharaAssets) {
        struct CharacterAssets *r = 0;
        struct CharacterAssets *p = (struct CharacterAssets *)Mem_New(0x20C);
        if (p) {
            CharaAssets_Ctor(p);
            r = p;
        }
        g_CharaAssets = r;
    }
    return g_CharaAssets != 0;
}
