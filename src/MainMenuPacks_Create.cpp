#include "game/funcs.h"
#include "game/character_assets.h"
extern "C" struct CharacterAssets *g_MainMenuPacks;
extern "C" void MainMenuPacks_Ctor(struct CharacterAssets *);

extern "C" bool MainMenuPacks_Create(void)
{
    if (!g_MainMenuPacks) {
        struct CharacterAssets *r = 0;
        struct CharacterAssets *p = (struct CharacterAssets *)Mem_New(0x20C);
        if (p) {
            MainMenuPacks_Ctor(p);
            r = p;
        }
        g_MainMenuPacks = r;
    }
    return g_MainMenuPacks != 0;
}
