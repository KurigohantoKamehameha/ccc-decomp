#include "game/funcs.h"
#include "game/tutorial.h"
extern const char *g_TutorialNames[1];
extern const char s_pack_tutorial_s[1];
extern int sprintf(char *, const char *, ...);
extern void LoadScreen_SetMode(int);
void Tutorial_LoadPack(Tutorial *tutorial, int id)
{
    char path[256];
    int one = 1;
    int missing;
    tutorial->f4C = one;
    sprintf(path, s_pack_tutorial_s, g_TutorialNames[id]);
    missing = -1;
    Pak_Request(path, 0x400, -1, 0, 0);
    tutorial->f58 = one;
    tutorial->f68 = 0;
    tutorial->f5C = 0;
    tutorial->f60 = 0;
    tutorial->f64 = missing;
    if (tutorial->f48 != 0x1F)
        LoadScreen_SetMode(1);
}
