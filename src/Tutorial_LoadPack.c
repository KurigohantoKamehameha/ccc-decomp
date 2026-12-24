#include "game/funcs.h"
#include "game/tutorial.h"
extern const char *g_TutorialNames[1];
extern const char s_pack_tutorial_s[1];
extern int sprintf(char *, const char *, ...);
extern void LoadScreen_SetMode(int);
void Tutorial_LoadPack(Tutorial *s, int id)
{
    char path[256];
    int one = 1;
    int missing;
    s->f4C = one;
    sprintf(path, s_pack_tutorial_s, g_TutorialNames[id]);
    missing = -1;
    Pak_Request(path, 0x400, -1, 0, 0);
    s->f58 = one;
    s->f68 = 0;
    s->f5C = 0;
    s->f60 = 0;
    s->f64 = missing;
    if (s->f48 != 0x1F)
        LoadScreen_SetMode(1);
}
