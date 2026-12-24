#include "game/funcs.h"
typedef struct { char pad[0x48]; int current, pending, f50, f54, visible, f5C, f60, f64, f68; } Tutorial;
extern const char *g_TutorialNames[1];
extern const char s_pack_tutorial_s[1];
extern int sprintf(char *, const char *, ...);
extern void LoadScreen_SetMode(int);
void Tutorial_LoadPack(Tutorial *s, int id)
{
    char path[256];
    int one = 1;
    int missing;
    s->pending = one;
    sprintf(path, s_pack_tutorial_s, g_TutorialNames[id]);
    missing = -1;
    Pak_Request(path, 0x400, -1, 0, 0);
    s->visible = one;
    s->f68 = 0;
    s->f5C = 0;
    s->f60 = 0;
    s->f64 = missing;
    if (s->current != 0x1F)
        LoadScreen_SetMode(1);
}
