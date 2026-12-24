#include "game/tutorial.h"
#include "game/libc_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/pak_funcs.h"
#include "game/tutorial_funcs.h"

extern "C" {
extern const char *g_TutorialNames[1];
extern const char s_pack_tutorial_s[1];

void Tutorial_LoadPack(Tutorial *tutorial, int id)
{
    char path[256];
    int one = 1;
    int missing;
    tutorial->state = one;
    sprintf(path, s_pack_tutorial_s, g_TutorialNames[id]);
    missing = -1;
    Pak_Request(path, 0x400, -1, 0, 0);
    tutorial->fadeMode = one;
    tutorial->fadeColor = 0;
    tutorial->fadeTime = 0;
    tutorial->fadeFrom = 0;
    tutorial->fadeTo = missing;
    if (tutorial->tutorialId != 0x1F)
        LoadScreen_SetMode(1);
}
}
